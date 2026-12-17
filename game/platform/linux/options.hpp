#pragma once
#include "cheats.hpp"
#include <cstdio>
#include <cstdlib>
#include <cstring>

namespace crimsongem {
// This layout is specific to ULUS10400 v1.00 and the native module base.
// Only touch the live logo event, leaving system data, movies, and the
// title transition to the original script.
inline void onPoll(psprecomp::State &s) {
  using namespace psprecomp;
  static const bool shortLogos = std::getenv("CGS_SKIP_LOGOS");
  static const auto cheatsEnabled = [] {
    auto *value = std::getenv("CGS_CHEATS");
    return value ? std::strtoul(value, nullptr, 10) : 0UL;
  }();
  if (s.memory_size < 0x3fa0e0)
    return;
  const unsigned base = s.memory_base;
  if (shortLogos) {
    constexpr unsigned logo = 0x1e8714;
    const auto *script = s.memory + logo;
    if (!std::memcmp(script, u"logo", 10) &&
        !std::memcmp(script + 0x178, u"openning", 18) &&
        !std::memcmp(script + 0x1b2, u"title", 12) &&
        load32(s, base + logo + 0x70) == 3000) {
      for (unsigned offset : {0x64, 0x70, 0x7c, 0x88, 0x94, 0xc0, 0xcc, 0xd8,
                              0xe4, 0x110, 0x11c, 0x128}) {
        auto address = base + logo + offset;
        auto delay = load32(s, address);
        if (delay == 1000 || delay == 3000)
          store32(s, address, 1);
      }
      std::fprintf(stderr, "[intro] shortened logo delays\n");
    }
  }
  if (cheatsEnabled && !std::memcmp(s.memory + 0x3e7070, u"chr001.nri", 22)) {
    if (cheatsEnabled & (1u << Gelder))
      store32(s, base + 0x3fa0d8, 9999999);
    if (cheatsEnabled & (1u << Skill))
      store32(s, base + 0x3fa0dc, 30000);
    if (cheatsEnabled & (1u << Experience))
      store32(s, base + 0x3e7664, 9999999);
  }
}
} // namespace crimsongem
