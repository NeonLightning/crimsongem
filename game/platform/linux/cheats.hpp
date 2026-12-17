#pragma once
namespace crimsongem {
struct Choice {
  const char *key;
  const char *label;
};
enum Cheat { Gelder, Skill, Experience, Count };
inline constexpr Choice cheats[] = {
    {"gelder", "Keep 9,999,999 Gelder"},
    {"sp", "Keep 30,000 skill points"},
    {"exp", "Set Killian’s experience to 9,999,999"}};
static_assert(sizeof(cheats) / sizeof(Choice) == Count);
} // namespace crimsongem
