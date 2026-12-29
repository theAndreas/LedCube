// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later
//
// What the tests of test/unit/ledcube/effect/HotAirBalloonTest.cpp share.

#ifndef LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_EFFECT_HOTAIRBALLOONFIXTURE_H_
#define LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_EFFECT_HOTAIRBALLOONFIXTURE_H_

#include <gtest/gtest.h>
#include <stdint.h>

#include "ledcube/Frame.h"

namespace ledcube {

class HotAirBalloonTest : public ::testing::Test {};

// The voxels `frame` lights on the floor in the row along y at `x`.
inline uint8_t CountLitInRowOfTheFloor(Frame const& frame, uint8_t x) {
  uint8_t lit{0u};
  for (uint8_t y{0u}; y < kLedsPerSide; y++) {
    lit = static_cast<uint8_t>(lit + frame.GetVoxel(x, y, 0u));
  }
  return lit;
}

}  // namespace ledcube

#endif  // LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_EFFECT_HOTAIRBALLOONFIXTURE_H_
