// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later
//
// What the tests of test/unit/ledcube/effect/RandomFillTest.cpp share.

#ifndef LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_EFFECT_RANDOMFILLFIXTURE_H_
#define LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_EFFECT_RANDOMFILLFIXTURE_H_

#include <gtest/gtest.h>
#include <stdint.h>

#include "ledcube/Frame.h"
#include "ledcube/effect/RandomFill.h"
#include "ledcube/effect/random.h"

namespace ledcube {

inline void StepBy(RandomFill& fill, uint8_t steps) {
  for (uint8_t i{0u}; i < steps; i++) {
    fill.Step();
  }
}

// Each test seeds the effects with 1: the cube fills from the LFSR's 138 and
// empties from its 145.
class RandomFillTest : public ::testing::Test {
 protected:
  void SetUp() override { SeedEffects(1u); }
};

}  // namespace ledcube

#endif  // LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_EFFECT_RANDOMFILLFIXTURE_H_
