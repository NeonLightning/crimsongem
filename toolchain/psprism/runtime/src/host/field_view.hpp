#pragma once
#include <atomic>
#include <memory>
#include <vector>
namespace cgs {
struct Field {
  unsigned cache, width, height;
  int x, y, dx, dy;
  std::vector<unsigned> pixels;
};
// The GE can consume a terrain submission before the actor lists run.
// Retain the camera for both lists and transfer one snapshot to the renderer.
inline thread_local std::shared_ptr<const Field> current, pendingField;
constexpr int zoomStep = 5, maxZoom = 50;
constexpr bool validZoom(int value) {
  return value >= 0 && value <= maxZoom && value % zoomStep == 0;
}
inline std::atomic<int> zoom{0};
} // namespace cgs
