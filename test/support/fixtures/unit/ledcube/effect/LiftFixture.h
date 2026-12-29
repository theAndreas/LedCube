// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later
//
// What the tests of test/unit/ledcube/effect/LiftTest.cpp share.

#ifndef LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_EFFECT_LIFTFIXTURE_H_
#define LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_EFFECT_LIFTFIXTURE_H_

#include <gtest/gtest.h>
#include <stdint.h>

#include <string>

#include "ledcube/Frame.h"

namespace ledcube {

class LiftTest : public ::testing::Test {};

// The layer of the bottom of the cabin in `frame`: the lowest that is lit from
// x 4 to 7 at the side of the cabin, y 2.
inline uint8_t LayerOfTheLift(Frame const& frame) {
  uint8_t z{0u};
  while ((z < kLastCoordinate) && (frame.GetVoxelsX(2u, z) < 0xF0u)) {
    z++;
  }
  return z;
}

// The x of the passenger on the lowest floor at y 3 and of that at y 4, as "0
// 2", and "-" for none.
inline std::string PassengersOnTheFloor(Frame const& frame) {
  std::string at_y_3{"-"};
  std::string at_y_4{"-"};
  for (uint8_t x{0u}; x < 4u; x++) {
    at_y_3 = (frame.GetVoxel(x, 3u, 1u) != 0u) ? std::to_string(x) : at_y_3;
    at_y_4 = (frame.GetVoxel(x, 4u, 1u) != 0u) ? std::to_string(x) : at_y_4;
  }
  return at_y_3 + " " + at_y_4;
}

}  // namespace ledcube

#endif  // LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_EFFECT_LIFTFIXTURE_H_
