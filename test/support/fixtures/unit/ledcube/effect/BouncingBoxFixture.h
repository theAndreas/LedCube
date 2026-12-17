// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later
//
// What the tests of test/unit/ledcube/effect/BouncingBoxTest.cpp share.

#ifndef LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_EFFECT_BOUNCINGBOXFIXTURE_H_
#define LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_EFFECT_BOUNCINGBOXFIXTURE_H_

#include <gtest/gtest.h>
#include <stdint.h>

#include <ostream>
#include <string>

#include "ledcube/effect/BouncingBox.h"
#include "ledcube/effect/random.h"

namespace ledcube {

inline void StepBy(BouncingBox& box, uint8_t steps) {
  for (uint8_t i{0u}; i < steps; i++) {
    box.Step();
  }
}

// Each test seeds the effects with 1: the box moves 4 quarters of a voxel a
// step along x, 2 along y and 3 along z.
class BouncingBoxTest : public ::testing::Test {
 protected:
  void SetUp() override { SeedEffects(1u); }
};

/*
 * A seed, and the row along x of the box after 4 steps, at the y and z of its
 * lowest corner: after 4 steps of 2, 3 or 4 quarters, that corner lies at 2, 3
 * or 4, the speed of each axis. The seeds give each of the six ways to share
 * the three speeds among the axes.
 */
struct SpeedCase {
  char const* name;
  uint32_t seed;
  uint8_t y;
  uint8_t z;
  uint8_t row;
};

inline void PrintTo(SpeedCase const& sample, std::ostream* out) {
  *out << sample.name;
}

inline std::string NameOf(::testing::TestParamInfo<SpeedCase> const& info) {
  return info.param.name;
}

class BouncingBoxSpeedTest : public ::testing::TestWithParam<SpeedCase> {};

}  // namespace ledcube

#endif  // LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_EFFECT_BOUNCINGBOXFIXTURE_H_
