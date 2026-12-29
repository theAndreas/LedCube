// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later
//
// What the tests of test/unit/ledcube/effect/TrampolineTest.cpp share.

#ifndef LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_EFFECT_TRAMPOLINEFIXTURE_H_
#define LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_EFFECT_TRAMPOLINEFIXTURE_H_

#include <gtest/gtest.h>
#include <stdint.h>

#include "ledcube/Frame.h"

namespace ledcube {

class TrampolineTest : public ::testing::Test {};

// The highest layer that `frame` lights in the middle, where the ball flies.
inline uint8_t HighestLayerOfTheBall(Frame const& frame) {
  uint8_t z{kLastCoordinate};
  while ((z > 0u) && (frame.GetVoxel(3u, 3u, z) == 0u)) {
    z--;
  }
  return z;
}

}  // namespace ledcube

#endif  // LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_EFFECT_TRAMPOLINEFIXTURE_H_
