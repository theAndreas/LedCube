// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later
//
// What the tests of test/unit/ledcube/effect/SpinningTopTest.cpp share.

#ifndef LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_EFFECT_SPINNINGTOPFIXTURE_H_
#define LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_EFFECT_SPINNINGTOPFIXTURE_H_

#include <gtest/gtest.h>
#include <stdint.h>

#include "ledcube/effect/SpinningTop.h"
#include "test/support/frames.h"
#include "test/support/stepping.h"

namespace ledcube {

class SpinningTopTest : public ::testing::Test {};

// The voxels that change from a step to the next, over `steps` from `first` on.
inline uint16_t CountChanging(uint16_t first, uint16_t steps) {
  uint16_t changing{0u};
  for (uint16_t i{0u}; i < steps; i++) {
    auto const step{static_cast<uint16_t>(first + i)};
    auto const next{static_cast<uint16_t>(step + 1u)};
    changing = static_cast<uint16_t>(
        changing + CountDiffering(SeenAfter<SpinningTop>(step),
                                  SeenAfter<SpinningTop>(next)));
  }
  return changing;
}

}  // namespace ledcube

#endif  // LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_EFFECT_SPINNINGTOPFIXTURE_H_
