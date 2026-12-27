// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later
//
// What the tests of test/unit/ledcube/effect/LifeInSpaceTest.cpp share.

#ifndef LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_EFFECT_LIFEINSPACEFIXTURE_H_
#define LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_EFFECT_LIFEINSPACEFIXTURE_H_

#include <gtest/gtest.h>
#include <stdint.h>

#include "ledcube/Frame.h"
#include "ledcube/effect/LifeInSpace.h"
#include "ledcube/effect/random.h"
#include "test/support/frames.h"

namespace ledcube {

// Each test seeds the effects with 1, so that it knows their chance.
class LifeInSpaceTest : public ::testing::Test {
 protected:
  void SetUp() override { SeedEffects(1u); }
};

/*
 * A generation of the cell at 3, 3, 3, living where `alive`, and the first
 * `neighbours` of its 26, row by row from 2, 2, 2 to 4, 4, 4.
 */
inline Frame LifeAboutTheMiddle(bool alive, uint8_t neighbours) {
  Frame generation;
  uint8_t left{neighbours};
  for (uint8_t cell{0u}; cell < 27u; cell++) {
    bool const is_middle{cell == 13u};
    bool const lives{is_middle ? alive : (left > 0u)};
    left = static_cast<uint8_t>(left - ((lives && !is_middle) ? 1u : 0u));
    generation.WriteVoxel(static_cast<uint8_t>(2u + (cell % 3u)),
                          static_cast<uint8_t>(2u + ((cell / 3u) % 3u)),
                          static_cast<uint8_t>(2u + (cell / 9u)), lives);
  }
  return generation;
}

// Whether the cell at 3, 3, 3 lives a generation after LifeAboutTheMiddle().
inline bool MiddleLivesNext(bool alive, uint8_t neighbours) {
  Frame const next{
      internal::NextInSpace(LifeAboutTheMiddle(alive, neighbours))};
  return next.GetVoxel(3u, 3u, 3u) != 0u;
}

// How the effect went on over many steps.
struct Lived {
  // The most steps from one generation of chance to the next.
  uint16_t longest;
  // The generations of chance after the first.
  uint16_t anew;
};

// Watches `effect` for `steps` steps: a generation that is not the one the
// rule makes of the one before is one of chance.
inline Lived Watched(LifeInSpace& effect, uint16_t steps) {
  Lived lived{};
  uint16_t age{0u};
  Frame before;
  effect.Step();
  effect.Draw(before);
  for (uint16_t i{0u}; i < steps; i++) {
    effect.Step();
    Frame now;
    effect.Draw(now);
    age++;
    if (CountDiffering(now, internal::NextInSpace(before)) != 0u) {
      lived.anew++;
      lived.longest = (age > lived.longest) ? age : lived.longest;
      age = 0u;
    }
    before = now;
  }
  return lived;
}

}  // namespace ledcube

#endif  // LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_EFFECT_LIFEINSPACEFIXTURE_H_
