#pragma once
#include "cheats.hpp"
#include <cstdio>
#include <cstdlib>
#include <cstring>

namespace crimsongem {
// This layout is specific to ULUS10400 v1.00 and the native module base.
// Only touch the live logo event, leaving system data, movies, and the
// title transition to the original script.
inline void skipIntro(psprecomp::State &s) {
  using namespace psprecomp;
  static const bool enabled = std::getenv("CGS_SKIP_LOGOS");
  if (!enabled || s.memory_base != 0x08800000 || s.memory_size < 0x1e8900)
    return;
  constexpr unsigned logo = 0x1e8714;
  auto *script = s.memory + logo;
  const unsigned address = s.memory_base + logo;
  if (load32(s, address + 0x5c) != 0xc006 ||
      load32(s, address + 0x70) != 3000 ||
      load32(s, address + 0x12c) != 0x5c00a ||
      std::memcmp(script, u"logo", 10) ||
      std::memcmp(script + 0x134, u"001", 8) ||
      std::memcmp(script + 0x178, u"openning", 18) ||
      std::memcmp(script + 0x1b2, u"title", 12))
    return;
  // Omit all three fades and waits before the event interpreter starts.
  // Unload the initially selected image (000) in the existing cleanup.
  std::memmove(script + 0x5c, script + 0x12c, 0x1c2 - 0x12c);
  store32(s, address + 0x68, '0');
  std::fprintf(stderr, "[intro] skipped logo sequence\n");
}

inline void onPoll(psprecomp::State &s) {
  using namespace psprecomp;
  static const auto cheatsEnabled = [] {
    auto *value = std::getenv("CGS_CHEATS");
    return value ? std::strtoul(value, nullptr, 10) : 0UL;
  }();
  if (s.memory_size < 0x3fa0e0)
    return;
  const unsigned base = s.memory_base;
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
