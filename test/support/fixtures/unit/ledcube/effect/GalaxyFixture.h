// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later
//
// What the tests of test/unit/ledcube/effect/GalaxyTest.cpp share.

#ifndef LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_EFFECT_GALAXYFIXTURE_H_
#define LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_EFFECT_GALAXYFIXTURE_H_

#include <stdint.h>

#include "ledcube/Frame.h"

namespace ledcube {

// The voxels lit of the eight in the middle.
inline uint8_t CountLitInTheCore(Frame const& frame) {
  uint8_t lit{0u};
  for (uint8_t z{3u}; z <= 4u; z++) {
    for (uint8_t y{3u}; y <= 4u; y++) {
      lit = static_cast<uint8_t>(lit + frame.GetVoxel(3u, y, z) +
                                 frame.GetVoxel(4u, y, z));
    }
  }
  return lit;
}

// The columns lit in `frame` whose opposite, by half a turn about the axis, is
// not.
inline uint8_t CountColumnsWithoutTheirOpposite(Frame const& frame) {
  uint8_t alone{0u};
  for (uint8_t y{0u}; y < kLedsPerSide; y++) {
    for (uint8_t x{0u}; x < kLedsPerSide; x++) {
      auto const far_x{static_cast<uint8_t>(kLastCoordinate - x)};
      auto const far_y{static_cast<uint8_t>(kLastCoordinate - y)};
      bool const is_alone{(frame.GetVoxelsZ(x, y) != 0u) &&
                          (frame.GetVoxelsZ(far_x, far_y) == 0u)};
      alone = static_cast<uint8_t>(alone + (is_alone ? 1u : 0u));
    }
  }
  return alone;
}

}  // namespace ledcube

#endif  // LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_EFFECT_GALAXYFIXTURE_H_
