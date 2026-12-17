#pragma once
// Crimson Gem Saga US 1.00 only. The camera, list layout and return
// addresses below belong to the module validated by the image importer.
#include "generated.hpp"
#include "runtime/src/host/field_view.hpp"
#include <algorithm>
#include <cstring>
namespace cgs {
static thread_local std::shared_ptr<const Field> current;
using namespace psprecomp;
using namespace psprecomp::generated;
constexpr unsigned map = 0x8a40010;
static unsigned char *bytes(State &s, unsigned a, unsigned n) {
  if (a < s.memory_base || n > s.memory_size ||
      a - s.memory_base > s.memory_size - n)
    return nullptr;
  return (unsigned char *)patch::guest_to_host(s, a, n);
}
static unsigned w(State &s, unsigned a) {
  unsigned out = 0;
  if (auto p = bytes(s, a, 4))
    memcpy(&out, p, 4);
  return out;
}
static unsigned half(const unsigned char *p) { return p[0] + 256u * p[1]; }
static std::shared_ptr<const Field> capture(State &s, int amount) {
  auto read = [&](unsigned offset) { return w(s, map + offset); };
  int x = read(0x175c), y = read(0x1760);
  unsigned cols = read(0x8c), rows = read(0x90), layers = read(0xa0),
           sheets = read(0x88), count = read(0xac);
  if (!validZoom(amount) || !amount || s.memory_base != 0x08800000 ||
      cols < 60 || cols > 4096 || rows < 34 || rows > 4096 ||
      cols * rows != read(0x9c) || cols * 8 != read(0x94) ||
      rows * 8 != read(0x98) || x < 0 || y < 0 ||
      unsigned(x) > cols * 8 - 480 || unsigned(y) > rows * 8 - 272 ||
      read(0x1764) != unsigned(x + 480) || read(0x1768) != unsigned(y + 272) ||
      !layers || layers > 32 || !sheets || sheets > 256 || !count ||
      count > 65536 || read(0x3ec) > 50 || read(0x250) > 50)
    return {};
  // Only a single visible terrain plane is understood. Other planes here
  // hold collision data. Defer unsupported compositions to the game.
  auto flags = bytes(s, read(0x1330), layers);
  if (!flags || flags[0] ||
      std::find(flags + 1, flags + layers, 0) != flags + layers)
    return {};
  auto ids = bytes(s, read(0xa8), cols * rows * 2),
       desc = bytes(s, read(0xb0), count * 4);
  auto records = read(0x84), t = read(0x179c);
  if (!ids || !desc || !bytes(s, records, 76 * sheets) || !bytes(s, t, 28) ||
      w(s, t) != 512 || w(s, t + 4) != 512 ||
      !bytes(s, w(s, t + 24), 512 * 512))
    return {};
  auto f = std::make_shared<Field>();
  f->cache = w(s, t + 24);
  double scale = std::min({1. + amount * .01, cols / 60., rows / 34.});
  int width = int(480 * scale + .5), height = int(272 * scale + .5);
  if (width <= 480 || height <= 272)
    return {};
  f->width = width;
  f->height = height;
  f->x = std::clamp(x + 240 - width / 2, 0, int(cols * 8) - width);
  f->y = std::clamp(y + 136 - height / 2, 0, int(rows * 8) - height);
  f->dx = x - f->x;
  f->dy = y - f->y;
  f->pixels.resize(width * height, 0xff000000);
  unsigned pal[256];
  for (unsigned i = 0; i < 256; i++)
    pal[i] = read(0x1338 + 4 * i) | 0xff000000;
  struct Sheet {
    unsigned char *indices{}, *data{};
    unsigned tiles{};
  };
  std::vector<Sheet> tables(sheets);
  for (int j = -f->y % 8; j < height; j += 8)
    for (int i = -f->x % 8; i < width; i += 8) {
      unsigned id = half(ids + 2 * ((f->x + i) / 8 + cols * ((f->y + j) / 8)));
      if (id < 4)
        continue;
      if (id >= count)
        return {};
      auto d = desc + id * 4;
      if (d[0] >= sheets || d[1] >= 64 || d[2] >= 64 || (d[3] & 0x98))
        return {};
      auto &sheet = tables[d[0]];
      if (!sheet.data) {
        auto r = records + 76 * d[0], header = w(s, r + 64);
        if (!bytes(s, header, 28) || w(s, header) != 512 ||
            w(s, header + 8) != 512)
          return {};
        unsigned lines = w(s, header + 4);
        if (!lines || lines > 512 || lines % 8)
          return {};
        sheet.tiles = 64 * (lines / 8);
        sheet.indices = bytes(s, w(s, r + 72), 2 * sheet.tiles);
        sheet.data = bytes(s, w(s, header + 24), 512 * lines);
        if (!sheet.indices || !sheet.data)
          return {};
      }
      if (d[1] + 64u * d[2] >= sheet.tiles)
        return {};
      auto n = half(sheet.indices + 2 * (d[1] + 64 * d[2]));
      if (n >= sheet.tiles)
        return {};
      auto p = sheet.data + 8 * ((n % 64) + 512 * (n / 64));
      for (int v = std::max(0, -j); v < std::min(8, height - j); v++)
        for (int u = std::max(0, -i); u < std::min(8, width - i); u++)
          f->pixels[(j + v) * width + i + u] = pal[p[v * 512 + u]];
    }
  return f;
}
static bool field(State &s) {
  if (!s.gpr[4]) {
    current =
        s.gpr[31] == s.memory_base + 0x854 ? capture(s, zoom.load()) : nullptr;
    pendingField() = current;
  } else if (s.gpr[31] != s.memory_base + 0x85c)
    current.reset();
  patch::BypassGuard guard(patch::g_active_patch);
  return run_function_0004de88(s, s.memory_base + 0x4de88);
}
static bool list(State &s) {
  auto sp = s.gpr[29];
  auto ra = s.gpr[31] - s.memory_base;
  patch::BypassGuard guard(patch::g_active_patch);
  auto ok = run_function_0002889c(s, s.memory_base + 0x2889c);
  if (!ok || (ra != 0x4fde0 && ra != 0x5014c) || !current || s.gpr[19] != map ||
      s.pc != s.memory_base + ra || s.branch_pending || !bytes(s, sp, 0x310))
    return ok;
  auto &f = *current;
  int bounds[] = {f.x, f.y, f.x + int(f.width), f.y + int(f.height)};
  auto put = [&](unsigned off, unsigned value) {
    memcpy(bytes(s, sp + off, 4), &value, 4);
  };
  // The moving actor pass copies from this pointer across dispatches.
  // These four scratch words are reused only after that pass finishes.
  if (ra == 0x4fde0 && w(s, sp + 0x298) == map + 0x175c) {
    memcpy(bytes(s, sp + 0x288, 16), bounds, 16);
    put(0x298, sp + 0x288);
  }
  // Static objects read the global camera directly. Populate the two
  // 50-entry arrays after the guest clears them, then resume at its sort.
  // The camera used for movement and interaction stays unchanged.
  if (ra == 0x5014c && w(s, sp + 0x2c4) == map + 4) {
    auto count = w(s, map + 0x250), base = w(s, map + 0x1334);
    if (count > 50 || !bytes(s, base, 0x900 * count))
      return ok;
    unsigned used = 0;
    for (unsigned i = 0; i < count; i++) {
      auto a = base + i * 0x900;
      if (int(w(s, a + 0x840)) < bounds[0] ||
          int(w(s, a + 0x838)) > bounds[2] ||
          int(w(s, a + 0x844)) < bounds[1] || int(w(s, a + 0x83c)) > bounds[3])
        continue;
      put(0x1c0 + 4 * used, a);
      put(0xf8 + 4 * used, w(s, a + 0x844));
      used++;
    }
    s.gpr[13] = map + 4;
    s.gpr[16] = used;
    s.pc = s.memory_base + 0x501f4;
  }
  return ok;
}
RECOMP_PATCH_RAW(0x4de88, field);
RECOMP_PATCH_RAW(0x2889c, list);
} // namespace cgs
