// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later
//
// What the tests of test/unit/ledcube/effect/GrowingBoxTest.cpp share.

#ifndef LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_EFFECT_GROWINGBOXFIXTURE_H_
#define LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_EFFECT_GROWINGBOXFIXTURE_H_

#include <gtest/gtest.h>
#include <stdint.h>

#include "ledcube/effect/GrowingBox.h"
#include "ledcube/effect/random.h"

namespace ledcube {

inline void StepBy(GrowingBox& box, uint8_t steps) {
  for (uint8_t i{0u}; i < steps; i++) {
    box.Step();
  }
}

// Each test seeds the effects with 1: the box grows from the corner at
// 7, 0, 0 and shrinks into the one at 0, 7, 7.
class GrowingBoxTest : public ::testing::Test {
 protected:
  void SetUp() override { SeedEffects(1u); }
};

}  // namespace ledcube

#endif  // LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_EFFECT_GROWINGBOXFIXTURE_H_
