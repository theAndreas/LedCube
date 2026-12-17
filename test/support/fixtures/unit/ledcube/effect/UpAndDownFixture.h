// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later
//
// What the tests of test/unit/ledcube/effect/UpAndDownTest.cpp share.

#ifndef LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_EFFECT_UPANDDOWNFIXTURE_H_
#define LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_EFFECT_UPANDDOWNFIXTURE_H_

#include <gtest/gtest.h>
#include <stdint.h>

#include "ledcube/Frame.h"
#include "ledcube/effect/UpAndDown.h"
#include "ledcube/effect/random.h"

namespace ledcube {

inline void StepBy(UpAndDown& effect, uint8_t steps) {
  for (uint8_t i{0u}; i < steps; i++) {
    effect.Step();
  }
}

// The voxels lit in the top layer.
inline uint8_t CountedAtTheTop(Frame const& frame) {
  uint8_t count{0u};
  for (uint8_t y{0u}; y < kLedsPerSide; y++) {
    for (uint8_t x{0u}; x < kLedsPerSide; x++) {
      count = static_cast<uint8_t>(count + frame.GetVoxelFast(x, y, 7u));
    }
  }
  return count;
}

/*
 * Each test seeds the effects with 1: the columns drop in an order that
 * starts with (7, 0) and (5, 5) and ends with (4, 4), and rise in one that
 * starts with (0, 3) and ends with (5, 3).
 */
class UpAndDownTest : public ::testing::Test {
 protected:
  void SetUp() override { SeedEffects(1u); }
};

// After the hold and n steps, n columns have started, one a step.
class UpAndDownOneByOneTest : public ::testing::TestWithParam<uint8_t> {
 protected:
  void SetUp() override { SeedEffects(1u); }
};

}  // namespace ledcube

#endif  // LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_EFFECT_UPANDDOWNFIXTURE_H_
