// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later
//
// What the tests of test/unit/ledcube/effect/KnightsTourTest.cpp share.

#ifndef LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_EFFECT_KNIGHTSTOURFIXTURE_H_
#define LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_EFFECT_KNIGHTSTOURFIXTURE_H_

#include <gtest/gtest.h>
#include <stdint.h>

#include "ledcube/Frame.h"
#include "ledcube/effect/KnightsTour.h"

namespace ledcube {

class KnightsTourTest : public ::testing::Test {};

// The field on which the knight in `effect` stands: the column whose layer 2 is
// lit.
inline Voxel KnightIn(KnightsTour const& effect) {
  Frame frame;
  effect.Draw(frame);
  Voxel field{0u, 0u, 0u};
  for (uint8_t y{0u}; y < kLedsPerSide; y++) {
    for (uint8_t x{0u}; x < kLedsPerSide; x++) {
      field = (frame.GetVoxel(x, y, 2u) != 0u) ? Voxel{x, y, 0u} : field;
    }
  }
  return field;
}

// Steps `effect` on by a leap and the rest before it.
inline void StepLeap(KnightsTour& effect) {
  for (uint8_t step{0u}; step < 8u; step++) {
    effect.Step();
  }
}

}  // namespace ledcube

#endif  // LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_EFFECT_KNIGHTSTOURFIXTURE_H_
