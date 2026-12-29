// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later
//
// What the tests of test/unit/ledcube/effect/StaircaseTest.cpp share.

#ifndef LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_EFFECT_STAIRCASEFIXTURE_H_
#define LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_EFFECT_STAIRCASEFIXTURE_H_

#include <gtest/gtest.h>
#include <stdint.h>

#include <algorithm>
#include <string>

#include "ledcube/Frame.h"

namespace ledcube {

class StaircaseTest : public ::testing::Test {};

// Where `frame` shows the ball that is 2 voxels wide from `y` on, above the
// stairs: its lowest x and z, and its voxels, as "x0 z4 8"; "none" for none.
inline std::string PlaceOfTheBall(Frame const& frame, uint8_t y) {
  uint8_t lowest_x{kLedsPerSide};
  uint8_t lowest_z{kLedsPerSide};
  uint8_t lit{0u};
  for (uint8_t z{0u}; z < kLedsPerSide; z++) {
    for (uint8_t x{0u}; x < kLedsPerSide; x++) {
      uint8_t const stairs{frame.GetVoxel(x, 0u, z)};
      uint8_t const near{frame.GetVoxel(x, y, z)};
      uint8_t const far{frame.GetVoxel(x, static_cast<uint8_t>(y + 1u), z)};
      if ((stairs == 0u) && ((near + far) != 0)) {
        lowest_x = std::min(lowest_x, x);
        lowest_z = std::min(lowest_z, z);
        lit = static_cast<uint8_t>(lit + near + far);
      }
    }
  }
  if (lit == 0u) {
    return "none";
  }
  return "x" + std::to_string(lowest_x) + " z" + std::to_string(lowest_z) +
         " " + std::to_string(lit);
}

}  // namespace ledcube

#endif  // LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_EFFECT_STAIRCASEFIXTURE_H_
