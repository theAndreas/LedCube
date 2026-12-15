// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later
//
// What the tests of test/unit/ledcube/effect/LightningTest.cpp share.

#ifndef LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_EFFECT_LIGHTNINGFIXTURE_H_
#define LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_EFFECT_LIGHTNINGFIXTURE_H_

#include <gtest/gtest.h>
#include <stdint.h>

#include "ledcube/effect/Lightning.h"
#include "ledcube/effect/random.h"

namespace ledcube {

inline void StepBy(Lightning& lightning, uint8_t steps) {
  for (uint8_t i{0u}; i < steps; i++) {
    lightning.Step();
  }
}

// Each test seeds the effects with 1: the bolt runs from (3, 4, 7) through
// (5, 3, 5), (4, 2, 3) and (4, 1, 1) to (2, 2, 0).
class LightningTest : public ::testing::Test {
 protected:
  void SetUp() override { SeedEffects(1u); }
};

}  // namespace ledcube

#endif  // LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_EFFECT_LIGHTNINGFIXTURE_H_
