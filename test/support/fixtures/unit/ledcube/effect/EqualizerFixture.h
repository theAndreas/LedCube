// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later
//
// What the tests of test/unit/ledcube/effect/EqualizerTest.cpp share.

#ifndef LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_EFFECT_EQUALIZERFIXTURE_H_
#define LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_EFFECT_EQUALIZERFIXTURE_H_

#include <gtest/gtest.h>
#include <stdint.h>

#include "ledcube/effect/Equalizer.h"
#include "ledcube/effect/random.h"

namespace ledcube {

inline void StepBy(Equalizer& equalizer, uint8_t steps) {
  for (uint8_t i{0u}; i < steps; i++) {
    equalizer.Step();
  }
}

/*
 * Each test seeds the effects with 1: at the first step the bars, 2 x 2
 * columns each, from (0, 0) along x and then y, rise to 2, 5, 1 and 7, the
 * one at (0, 2) stays down, and the one at (6, 4) rises to 8; at the second,
 * the one at (0, 0) draws less and springs back to 1, while the one at
 * (4, 0) rises to 2; at the third, that one draws 2, no higher than it
 * stands, and springs back to 1.
 */
class EqualizerTest : public ::testing::Test {
 protected:
  void SetUp() override { SeedEffects(1u); }
};

}  // namespace ledcube

#endif  // LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_EFFECT_EQUALIZERFIXTURE_H_
