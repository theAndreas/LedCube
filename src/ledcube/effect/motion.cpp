// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/effect/motion.h"

#include <stdint.h>

namespace ledcube {
namespace internal {

void MoveAndBounce(Motion& motion, uint8_t most) {
  auto next{static_cast<int_fast16_t>(motion.quarters + motion.speed)};
  if ((next < 0) || (next > most)) {
    int_fast16_t const bound{(next < 0) ? int_fast16_t{0} : int_fast16_t{most}};
    next = static_cast<int_fast16_t>((2 * bound) - next);
    motion.speed = static_cast<int8_t>(-motion.speed);
  }
  motion.quarters = static_cast<uint8_t>(next);
}

uint8_t ToVoxel(uint8_t quarters) {
  return static_cast<uint8_t>((quarters + (kQuartersPerVoxel / 2u)) /
                              kQuartersPerVoxel);
}

uint8_t Nearer(uint8_t from, uint8_t to) {
  if (from < to) {
    return static_cast<uint8_t>(from + 1u);
  }
  return (from > to) ? static_cast<uint8_t>(from - 1u) : from;
}

}  // namespace internal
}  // namespace ledcube
