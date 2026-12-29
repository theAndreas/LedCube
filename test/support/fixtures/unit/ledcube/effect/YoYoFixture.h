// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later
//
// What the tests of test/unit/ledcube/effect/YoYoTest.cpp share.

#ifndef LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_EFFECT_YOYOFIXTURE_H_
#define LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_EFFECT_YOYOFIXTURE_H_

#include <gtest/gtest.h>
#include <stdint.h>

#include "ledcube/Frame.h"

namespace ledcube {

class YoYoTest : public ::testing::Test {};

// The layer of the axle in `frame`, seen at x 4 and y 3 between the discs.
inline uint8_t LayerOfTheYoYo(Frame const& frame) {
  uint8_t z{0u};
  while ((z < kLastCoordinate) && (frame.GetVoxel(4u, 3u, z) == 0u)) {
    z++;
  }
  return z;
}

}  // namespace ledcube

#endif  // LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_EFFECT_YOYOFIXTURE_H_
