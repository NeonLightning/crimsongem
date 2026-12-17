#pragma once
#include "field_hooks.hpp"
#include "options.hpp"
#include "runtime/src/stubs/mpeg/media_engine.hpp"
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <filesystem>
#include <fstream>

namespace crimsongem {
using namespace psprecomp;
struct Player {
  static constexpr unsigned idle = 1, ready = 2, playing = 4, paused = 8,
                            finished = 0x200, noData = 0x8061600c;
  bool sampledInput{};
  unsigned status = idle, video{}, audio{}, ticks{}, frames{}, blocks{},
           duration{};
  std::shared_ptr<mpeg_state::MediaEngine> engine;
  std::vector<unsigned char> pixels;
  unsigned open(State &s) {
    const auto *raw =
        reinterpret_cast<const char *>(mapped_address(s, s.gpr[5], 128));
    if (!raw || !std::memchr(raw, 0, 128))
      return 0x80616003;
    auto file = std::filesystem::path(raw).filename().string();
    for (auto &c : file)
      c = std::tolower(static_cast<unsigned char>(c));
    std::fprintf(stderr, "[movie] requested %s\n", file.c_str());
    if (file != "openning.pmf" && file != "staff.pmf")
      return 0x80616003;
    std::ifstream in(std::filesystem::path(std::getenv("RGL_DISC_ROOT")) /
                         "PSP_GAME/USRDIR/movie" / file,
                     std::ios::binary);
    std::vector<unsigned char> data(2048);
    if (!in.read(reinterpret_cast<char *>(data.data()), data.size()))
      return 0x80616003;
    auto header = mpeg_state::parse_psmf_header(data);
    if (!header || header->stream_size > 32 * 1024 * 1024)
      return 0x80616003;
    duration = header->last_timestamp - header->first_timestamp;
    data.resize(header->stream_size);
    in.seekg(header->stream_offset);
    if (!in.read(reinterpret_cast<char *>(data.data()), data.size()))
      return 0x80616003;
    engine = mpeg_state::create_media_engine(s.gpr[4], data.size() + 65536);
    video = engine->register_stream(0, 0);
    audio = engine->register_stream(1, 0);
    if (!engine->append_packets(data))
      return 0x80616003;
    auto q = engine->queue_stats();
    std::fprintf(stderr, "[movie] %zu video units, %zu audio units\n",
                 q.video_units, q.audio_units);
    status = ready;
    return 0;
  }
  unsigned call(State &s, unsigned pc) {
    auto arg = s.gpr[5];
    switch (pc) {
    case 0x9dfe8:
      *this = Player{};
      store32(s, s.gpr[4], 1);
      return 0;
    case 0x9dfe0:
      return 0; // This game always requests non-looping 5551.
    case 0x9dff8:
      return open(s);
    case 0x9e000:
      return 8192;
    case 0x9e038:
      store32(s, arg, duration);
      store32(s, arg + 4, 1);
      store32(s, arg + 8, 1);
      store32(s, arg + 12, 0);
      store32(s, arg + 16, 0);
      return 0;
    case 0x9e010:
      sampledInput = false;
      status = playing;
      return 0;
    case 0x9e048:
      return status;
    case 0x9e028:
      status = arg == 2 ? paused : playing;
      return 0;
    case 0x9e020:
      if (status == playing)
        ++ticks;
      return 0;
    case 0x9e008: {
      if (status != playing || !engine)
        return noData;
      auto stride = load32(s, arg);
      if (stride != 512)
        return 0x80616003;
      auto *dest = mapped_address(s, load32(s, arg + 4), 512 * 272 * 2);
      if (!dest)
        return 0x80616003;
      pixels.resize(512 * 272 * 2);
      if (ticks > frames * 2) {
        mpeg_state::VideoFrameInfo info{};
        do {
          if (!engine->next_access_unit(video)) {
            if (!engine->drain_video(pixels, stride, 1, info) ||
                !info.produced) {
              status = finished;
              return noData;
            }
          } else
            engine->decode_pending_video(pixels, stride, 1, info);
        } while (!info.produced);
        ++frames;
      }
      std::memcpy(dest, pixels.data(), pixels.size());
      store32(s, arg + 8, frames * 3003);
      return 0;
    }
    case 0x9e030: {
      if (status != playing || !engine ||
          blocks * 2048ULL * 60 > ticks * 44100ULL)
        return noData;
      auto *dest = mapped_address(s, arg, 8192);
      if (!dest || !engine->next_access_unit(audio))
        return noData;
      unsigned samples = 0;
      ++blocks;
      return engine->decode_pending_audio(
                 {reinterpret_cast<short *>(dest), 4096}, samples)
                 ? 0
                 : noData;
    }
    case 0x9dfd8:
    case 0x9dff0:
      std::fprintf(stderr,
                   "[movie] stopped after %u frames and %u audio blocks\n",
                   frames, blocks);
      status = ready;
      return 0;
    case 0x9e040:
    case 0x9e018:
      mpeg_state::delete_media_engine(s.gpr[4]);
      *this = Player{};
      return 0;
    default:
      return 0x8002013a;
    }
  }
};
inline Player player;

// Read the same sampled pad as the game. Keep the edge history across
// player creation so a held confirm from system data cannot skip a movie.
inline void movieInput(State &s, unsigned pad) {
  if (s.gpr[2] != 1 || !mapped_address(s, pad, 16))
    return;
  static unsigned previous{}, consumed{};
  const unsigned buttons = load32(s, pad + 4);
  const unsigned pressed = buttons & ~previous & 0xf3f9u;
  previous = buttons;
  consumed &= buttons;
  // A button already down on the first playback sample belongs to the
  // preceding prompt. Hide it from the game's own Start/Cross handler.
  if (player.status == Player::playing && !player.sampledInput) {
    player.sampledInput = true;
    consumed |= buttons & 0xf3f9u;
  } else if (player.status == Player::playing && pressed) {
    consumed |= pressed;
    player.status = Player::finished;
    std::fprintf(stderr, "[movie] skipped by button press\n");
  }
  if (consumed)
    store32(s, pad + 4, buttons & ~consumed);
}
} // namespace crimsongem
