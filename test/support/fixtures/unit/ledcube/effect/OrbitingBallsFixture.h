// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later
//
// What the tests of test/unit/ledcube/effect/OrbitingBallsTest.cpp share.

#ifndef LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_EFFECT_ORBITINGBALLSFIXTURE_H_
#define LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_EFFECT_ORBITINGBALLSFIXTURE_H_

#include <gtest/gtest.h>
#include <stdint.h>

#include <algorithm>

#include "ledcube/Frame.h"
#include "ledcube/effect/OrbitingBalls.h"
#include "test/support/frames.h"

namespace ledcube {

// The least voxels it lights at any of `steps` steps.
inline uint16_t FewestLitOver(OrbitingBalls& effect, uint16_t steps) {
  uint16_t fewest{512u};
  for (uint16_t i{0u}; i < steps; i++) {
    effect.Step();
    Frame frame;
    effect.Draw(frame);
    fewest = std::min(fewest, CountLit(frame));
  }
  return fewest;
}

}  // namespace ledcube

#endif  // LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_EFFECT_ORBITINGBALLSFIXTURE_H_
