// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later
//
// What the tests of test/unit/ledcube/effect/RocketLaunchTest.cpp share.

#ifndef LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_EFFECT_ROCKETLAUNCHFIXTURE_H_
#define LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_EFFECT_ROCKETLAUNCHFIXTURE_H_

#include <gtest/gtest.h>
#include <stdint.h>

#include "ledcube/Frame.h"
#include "ledcube/effect/RocketLaunch.h"
#include "ledcube/effect/random.h"

namespace ledcube {

// Each test seeds the effects with 1, so that it knows their chance.
class RocketLaunchTest : public ::testing::Test {
 protected:
  void SetUp() override { SeedEffects(1u); }
};

// What the effect shows `steps` after its start.
inline Frame SeenAfter(uint16_t steps) {
  RocketLaunch effect;
  for (uint16_t i{0u}; i < steps; i++) {
    effect.Step();
  }
  Frame frame;
  effect.Draw(frame);
  return frame;
}

}  // namespace ledcube

#endif  // LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_EFFECT_ROCKETLAUNCHFIXTURE_H_
