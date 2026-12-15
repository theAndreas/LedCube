// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later
//
// What the tests of test/unit/ledcube/effect/DigitalRainTest.cpp share.

#ifndef LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_EFFECT_DIGITALRAINFIXTURE_H_
#define LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_EFFECT_DIGITALRAINFIXTURE_H_

#include <gtest/gtest.h>
#include <stdint.h>

#include "ledcube/effect/DigitalRain.h"
#include "ledcube/effect/random.h"

namespace ledcube {

inline void StepBy(DigitalRain& rain, uint8_t steps) {
  for (uint8_t i{0u}; i < steps; i++) {
    rain.Step();
  }
}

// Each test seeds the effects with 1: the streaks fall where Rain's drops
// do, the first at x 1 and y 7.
class DigitalRainTest : public ::testing::Test {
 protected:
  void SetUp() override { SeedEffects(1u); }
};

}  // namespace ledcube

#endif  // LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_EFFECT_DIGITALRAINFIXTURE_H_
