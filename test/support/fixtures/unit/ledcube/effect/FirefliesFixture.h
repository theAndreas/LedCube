// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later
//
// What the tests of test/unit/ledcube/effect/FirefliesTest.cpp share.

#ifndef LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_EFFECT_FIREFLIESFIXTURE_H_
#define LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_EFFECT_FIREFLIESFIXTURE_H_

#include <gtest/gtest.h>
#include <stdint.h>

#include "ledcube/Frame.h"
#include "ledcube/effect/Fireflies.h"
#include "ledcube/effect/random.h"
#include "test/support/frames.h"

namespace ledcube {

// Each test seeds the effects with 1, so that it knows their chance.
class FirefliesTest : public ::testing::Test {
 protected:
  void SetUp() override { SeedEffects(1u); }
};

/*
 * Steps `effect` until all 24 fireflies start to flash in the same step, 5000
 * steps at most, and returns the steps it took. Before, all may be lit at once
 * for a moment while some start later than others.
 */
inline uint16_t StepUntilAllFlash(Fireflies& effect) {
  uint16_t steps{0u};
  uint16_t before{24u};
  uint16_t lit{0u};
  while (((before != 0u) || (lit < 24u)) && (steps < 5000u)) {
    before = lit;
    effect.Step();
    Frame frame;
    effect.Draw(frame);
    lit = CountLit(frame);
    steps++;
  }
  return steps;
}

// The most voxels lit at once in the next `steps`.
inline uint16_t MostLitOver(Fireflies& effect, uint16_t steps) {
  uint16_t most{0u};
  for (uint16_t i{0u}; i < steps; i++) {
    effect.Step();
    Frame frame;
    effect.Draw(frame);
    uint16_t const lit{CountLit(frame)};
    most = (lit > most) ? lit : most;
  }
  return most;
}

// The steps the slowest of the seeds 1 to `seeds` takes until all flash at
// once.
inline uint16_t SlowestOfSeeds(uint32_t seeds) {
  uint16_t slowest{0u};
  for (uint32_t seed{1u}; seed <= seeds; seed++) {
    SeedEffects(seed);
    Fireflies effect;
    uint16_t const steps{StepUntilAllFlash(effect)};
    slowest = (steps > slowest) ? steps : slowest;
  }
  return slowest;
}

}  // namespace ledcube

#endif  // LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_EFFECT_FIREFLIESFIXTURE_H_
