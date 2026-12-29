// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later
//
// What the tests of test/unit/ledcube/effect/FerrisWheelTest.cpp share.

#ifndef LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_EFFECT_FERRISWHEELFIXTURE_H_
#define LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_EFFECT_FERRISWHEELFIXTURE_H_

#include <gtest/gtest.h>
#include <stdint.h>

#include "ledcube/Frame.h"

namespace ledcube {

class FerrisWheelTest : public ::testing::Test {};

// The cells of 2 x 2 voxels, one beside the other in the plane between the
// spokes, at x 3, that `frame` lights whole: the lower left corners of cabins.
inline uint8_t CountCabins(Frame const& frame) {
  uint8_t cabins{0u};
  for (uint8_t z{0u}; z < kLastCoordinate; z++) {
    for (uint8_t y{0u}; y < kLastCoordinate; y++) {
      auto const beside{static_cast<uint8_t>(y + 1u)};
      auto const above{static_cast<uint8_t>(z + 1u)};
      bool const is_whole{(frame.GetVoxel(3u, y, z) != 0u) &&
                          (frame.GetVoxel(3u, beside, z) != 0u) &&
                          (frame.GetVoxel(3u, y, above) != 0u) &&
                          (frame.GetVoxel(3u, beside, above) != 0u)};
      cabins = static_cast<uint8_t>(cabins + (is_whole ? 1u : 0u));
    }
  }
  return cabins;
}

}  // namespace ledcube

#endif  // LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_EFFECT_FERRISWHEELFIXTURE_H_
