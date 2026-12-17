// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later
//
// What the tests of test/unit/ledcube/effect/BouncingBoxTest.cpp share.

#ifndef LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_EFFECT_BOUNCINGBOXFIXTURE_H_
#define LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_EFFECT_BOUNCINGBOXFIXTURE_H_

#include <gtest/gtest.h>
#include <stdint.h>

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

}  // namespace ledcube

#endif  // LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_EFFECT_BOUNCINGBOXFIXTURE_H_
