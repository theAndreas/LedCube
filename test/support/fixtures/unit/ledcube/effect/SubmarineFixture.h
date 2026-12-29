// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later
//
// What the tests of test/unit/ledcube/effect/SubmarineTest.cpp share.

#ifndef LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_EFFECT_SUBMARINEFIXTURE_H_
#define LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_EFFECT_SUBMARINEFIXTURE_H_

#include <gtest/gtest.h>
#include <stdint.h>

#include "ledcube/Frame.h"

namespace ledcube {

class SubmarineTest : public ::testing::Test {};

// The lowest layer of the hull in `frame`, seen at its bow.
inline uint8_t LayerOfTheHull(Frame const& frame) {
  uint8_t z{0u};
  while ((z < kLastCoordinate) && (frame.GetVoxel(6u, 3u, z) == 0u)) {
    z++;
  }
  return z;
}

// How many voxels `frame` lights of the periscope, in the layers above the
// tower of a submarine in layer 2.
inline uint8_t LengthOfThePeriscope(Frame const& frame) {
  uint8_t length{0u};
  for (uint8_t z{5u}; z < kLedsPerSide; z++) {
    length = static_cast<uint8_t>(length + frame.GetVoxel(4u, 3u, z));
  }
  return length;
}

}  // namespace ledcube

#endif  // LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_EFFECT_SUBMARINEFIXTURE_H_
