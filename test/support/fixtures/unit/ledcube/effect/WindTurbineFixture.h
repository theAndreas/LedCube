// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later
//
// What the tests of test/unit/ledcube/effect/WindTurbineTest.cpp share.

#ifndef LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_EFFECT_WINDTURBINEFIXTURE_H_
#define LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_EFFECT_WINDTURBINEFIXTURE_H_

#include <gtest/gtest.h>
#include <stdint.h>
#include <utl/attributes.h>

#include "ledcube/Frame.h"
#include "ledcube/effect/WindTurbine.h"
#include "ledcube/effect/random.h"
#include "test/support/frames.h"

namespace ledcube {

class WindTurbineTest : public ::testing::Test {};

// The voxels `frame` lights of the tower: the four columns about the axis, up
// to layer 3.
inline uint8_t CountLitOfTheTower(Frame const& frame) {
  uint8_t lit{0u};
  for (uint8_t z{0u}; z <= 3u; z++) {
    for (uint8_t y{3u}; y <= 4u; y++) {
      for (uint8_t x{3u}; x <= 4u; x++) {
        lit = static_cast<uint8_t>(lit + frame.GetVoxel(x, y, z));
      }
    }
  }
  return lit;
}

// Steps `effect` by `steps` and returns on how many its picture changes, at
// most 255.
inline uint8_t StepsThatMove(WindTurbine& effect, uint16_t steps) {
  uint8_t moving{0u};
  for (uint16_t i{0u}; i < steps; i++) {
    Frame before;
    Frame after;
    effect.Draw(before);
    effect.Step();
    effect.Draw(after);
    bool const moves{CountDiffering(before, after) != 0u};
    moving =
        static_cast<uint8_t>(moving + ((moves && (moving < 255u)) ? 1u : 0u));
  }
  return moving;
}

// Seeds the chance of the effects so that the next wind comes from `wind`, and
// returns whether a seed does so.
inline bool SeedForAWindFrom(uint8_t wind) {
  constexpr uint32_t kSeeds{10000u};
  constexpr uint32_t kDirections{256u};
  for (uint32_t seed{1u}; seed <= kSeeds; seed++) {
    SeedEffects(seed);
    // The turbine draws the strength of a wind first.
    utl::Discard(
        internal::DrawnBelow(internal::WindTurbineSettings::kStrengths));
    if (internal::DrawnBelow(kDirections) == wind) {
      SeedEffects(seed);
      return true;
    }
  }
  return false;
}

}  // namespace ledcube

#endif  // LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_EFFECT_WINDTURBINEFIXTURE_H_
