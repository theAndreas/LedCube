// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later
//
// What the tests of test/unit/ledcube/effect/DoublePendulumTest.cpp share.

#ifndef LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_EFFECT_DOUBLEPENDULUMFIXTURE_H_
#define LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_EFFECT_DOUBLEPENDULUMFIXTURE_H_

#include <gtest/gtest.h>
#include <stdint.h>

#include "ledcube/Frame.h"
#include "ledcube/effect/DoublePendulum.h"
#include "ledcube/effect/random.h"
#include "test/support/frames.h"
#include "test/support/stepping.h"

namespace ledcube {

// Each test seeds the effects with 1, so that it knows their chance.
class DoublePendulumTest : public ::testing::Test {
 protected:
  void SetUp() override { SeedEffects(1u); }
};

// A pendulum at rest whose arms point to these angles from straight down, in
// 256ths of a turn.
inline internal::Pendulum HeldAt(uint8_t upper, uint8_t lower) {
  return internal::Pendulum{
      internal::Arm{static_cast<uint16_t>(upper * 256u), 0},
      internal::Arm{static_cast<uint16_t>(lower * 256u), 0}};
}

// The least and the most energy of a pendulum.
struct EnergyRange {
  int32_t least;
  int32_t most;
};

inline EnergyRange EnergyOver(internal::Pendulum& pendulum, uint16_t steps) {
  int32_t const now{internal::EnergyOf(pendulum)};
  EnergyRange range{now, now};
  for (uint16_t i{0u}; i < steps; i++) {
    pendulum = internal::Swung(pendulum);
    int32_t const energy{internal::EnergyOf(pendulum)};
    range.least = (energy < range.least) ? energy : range.least;
    range.most = (energy > range.most) ? energy : range.most;
  }
  return range;
}

inline void SwingBy(internal::Pendulum& pendulum, uint16_t steps) {
  for (uint16_t i{0u}; i < steps; i++) {
    pendulum = internal::Swung(pendulum);
  }
}

// The seeds of 1 to `seeds` whose pendulum shows after 200 steps what it shows
// after the first.
inline uint16_t CountStandingStill(uint16_t seeds) {
  uint16_t still{0u};
  for (uint16_t seed{1u}; seed <= seeds; seed++) {
    SeedEffects(seed);
    DoublePendulum effect;
    Frame first;
    Frame later;
    effect.Step();
    effect.Draw(first);
    StepBy(effect, 200u);
    effect.Draw(later);
    bool const is_still{CountDiffering(first, later) == 0u};
    still = static_cast<uint16_t>(still + (is_still ? 1u : 0u));
  }
  return still;
}

}  // namespace ledcube

#endif  // LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_EFFECT_DOUBLEPENDULUMFIXTURE_H_
