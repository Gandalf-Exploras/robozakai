#pragma once
#include <stdint.h>

namespace servo {
constexpr uint8_t addresses[] = {0x40, 0x41};
constexpr int channelsPerBoard = 16;
constexpr int channelCount = 2 * channelsPerBoard;

struct Route {
  uint8_t address;
  uint8_t channel;
};

// Logical allocation only. A route does not authorize motion.
constexpr bool resolve(int id, Route &out) {
  if (id < 0 || id >= channelCount) return false;
  out = {addresses[id / channelsPerBoard], uint8_t(id % channelsPerBoard)};
  return true;
}

constexpr bool checkRoutes() {
  Route r{};
  for (int id = 0; id < 32; ++id) {
    if (!resolve(id, r) || r.address != (id < 16 ? 0x40 : 0x41) ||
        r.channel != (id & 15)) return false;
  }
  return !resolve(-1, r) && !resolve(32, r) && !resolve(256, r);
}
static_assert(checkRoutes(), "Invalid PCA9685 routing");
}  // namespace servo
