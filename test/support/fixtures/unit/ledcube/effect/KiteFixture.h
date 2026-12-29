// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later
//
// What the tests of test/unit/ledcube/effect/KiteTest.cpp share.

#ifndef LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_EFFECT_KITEFIXTURE_H_
#define LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_EFFECT_KITEFIXTURE_H_

#include <gtest/gtest.h>
#include <stdint.h>

#include <string>

#include "ledcube/Frame.h"
#include "test/support/frames.h"

namespace ledcube {

class KiteTest : public ::testing::Test {};

// The lowest layer that `frame` lights by 5 voxels at least, as the kite's
// middle; 8 where there is none.
inline uint8_t LayerOfTheMiddle(Frame const& frame) {
  uint8_t z{0u};
  while ((z < kLedsPerSide) && (CountLitInLayer(frame, z) < 5u)) {
    z++;
  }
  return z;
}

// The row that `frame` lights at x 4, where the tail is, in the layer `z`: bit
// y for the voxel at y.
inline uint8_t TailAt(Frame const& frame, uint8_t z) {
  return frame.GetVoxelsY(4u, z);
}

// Where the upper tip of the kite is in `frame`, the highest voxel at x 6, as
// "y4 z6".
inline std::string PlaceOfTheTip(Frame const& frame) {
  uint8_t z{kLastCoordinate};
  while ((z > 0u) && (frame.GetVoxelsY(6u, z) == 0u)) {
    z--;
  }
  uint8_t y{0u};
  while ((y < kLastCoordinate) && (frame.GetVoxel(6u, y, z) == 0u)) {
    y++;
  }
  return "y" + std::to_string(y) + " z" + std::to_string(z);
}

}  // namespace ledcube

#endif  // LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_EFFECT_KITEFIXTURE_H_
