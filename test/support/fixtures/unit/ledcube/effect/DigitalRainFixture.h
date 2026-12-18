// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later
//
// What the tests of test/unit/ledcube/effect/DigitalRainTest.cpp share.

#ifndef LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_EFFECT_DIGITALRAINFIXTURE_H_
#define LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_EFFECT_DIGITALRAINFIXTURE_H_

#include <gtest/gtest.h>
#include <stdint.h>

#include <vector>

#include "ledcube/Frame.h"
#include "ledcube/effect/DigitalRain.h"
#include "ledcube/effect/random.h"
#include "ledcube/picture/Picture.h"

namespace ledcube {

inline void StepBy(DigitalRain& rain, uint8_t steps) {
  for (uint8_t i{0u}; i < steps; i++) {
    rain.Step();
  }
}

// The levels of a column of a picture, from the bottom up.
using Levels = std::vector<uint8_t>;

inline Levels LevelsAt(Picture const& picture, uint8_t x, uint8_t y) {
  Levels levels{};
  for (uint8_t z{0u}; z < kLedsPerSide; z++) {
    levels.push_back(picture.GetVoxel(x, y, z));
  }
  return levels;
}

// Each test seeds the effects with 1: the streaks fall where Rain's drops
// do, the first at x 1 and y 7.
class DigitalRainTest : public ::testing::Test {
 protected:
  void SetUp() override { SeedEffects(1u); }
};

}  // namespace ledcube

#endif  // LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_EFFECT_DIGITALRAINFIXTURE_H_
