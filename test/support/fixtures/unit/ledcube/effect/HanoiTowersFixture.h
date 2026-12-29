// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later
//
// What the tests of test/unit/ledcube/effect/HanoiTowersTest.cpp share.

#ifndef LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_EFFECT_HANOITOWERSFIXTURE_H_
#define LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_EFFECT_HANOITOWERSFIXTURE_H_

#include <gtest/gtest.h>
#include <stdint.h>

#include <string>

#include "ledcube/Frame.h"

namespace ledcube {

class HanoiTowersTest : public ::testing::Test {};

// The corner of a quarter of the floor.
struct Corner {
  uint8_t x;
  uint8_t y;
};

// The voxels `frame` lights in the 4 x 4 columns from `corner` on, a layer
// after the other from the floor on, as "16 16 0 0 0 0 0 0".
inline std::string TowerAt(Frame const& frame, Corner corner) {
  std::string tower;
  for (uint8_t z{0u}; z < kLedsPerSide; z++) {
    uint8_t lit{0u};
    for (uint8_t place{0u}; place < 16u; place++) {
      auto const x{static_cast<uint8_t>(corner.x + (place % 4u))};
      auto const y{static_cast<uint8_t>(corner.y + (place / 4u))};
      lit = static_cast<uint8_t>(lit + frame.GetVoxel(x, y, z));
    }
    tower += ((z == 0u) ? "" : " ") + std::to_string(lit);
  }
  return tower;
}

}  // namespace ledcube

#endif  // LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_EFFECT_HANOITOWERSFIXTURE_H_
