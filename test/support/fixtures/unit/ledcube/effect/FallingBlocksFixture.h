// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later
//
// What the tests of test/unit/ledcube/effect/FallingBlocksTest.cpp share.

#ifndef LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_EFFECT_FALLINGBLOCKSFIXTURE_H_
#define LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_EFFECT_FALLINGBLOCKSFIXTURE_H_

#include <gtest/gtest.h>
#include <stdint.h>

#include "ledcube/effect/FallingBlocks.h"
#include "ledcube/effect/random.h"

namespace ledcube {

inline void StepBy(FallingBlocks& blocks, uint16_t steps) {
  for (uint16_t i{0u}; i < steps; i++) {
    blocks.Step();
  }
}

/*
 * Each test seeds the effects with 1. The first block is an L of three cells,
 * (1, 0), (1, 1) and (2, 1), which lands on the floor at step 8; the second a
 * bar of two, (0, 2) and (1, 2), which appears as the first settles at step
 * 9. The block that appears at step 25 falls where it may and settles at step
 * 32 in layer 1, over a gap at the cell (3, 2). Layer 2 fills at step 165.
 */
class FallingBlocksTest : public ::testing::Test {
 protected:
  void SetUp() override { SeedEffects(1u); }
};

}  // namespace ledcube

#endif  // LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_EFFECT_FALLINGBLOCKSFIXTURE_H_
