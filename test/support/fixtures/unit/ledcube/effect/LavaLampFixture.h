// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later
//
// What the tests of test/unit/ledcube/effect/LavaLampTest.cpp share.

#ifndef LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_EFFECT_LAVALAMPFIXTURE_H_
#define LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_EFFECT_LAVALAMPFIXTURE_H_

#include <gtest/gtest.h>
#include <stdint.h>

#include "ledcube/Frame.h"
#include "ledcube/effect/LavaLamp.h"

namespace ledcube {

class LavaLampTest : public ::testing::Test {};

// How often the small blob comes to the cap within 256 steps, seen at x 4 and y
// 1, where the cap does not reach.
inline uint8_t RisesOfTheSmallBlob() {
  LavaLamp effect;
  uint8_t rises{0u};
  bool was_there{false};
  for (uint16_t step{0u}; step < 256u; step++) {
    Frame frame;
    effect.Draw(frame);
    bool const is_there{frame.GetVoxel(4u, 1u, 7u) != 0u};
    rises = static_cast<uint8_t>(rises + ((is_there && !was_there) ? 1u : 0u));
    was_there = is_there;
    effect.Step();
  }
  return rises;
}

}  // namespace ledcube

#endif  // LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_EFFECT_LAVALAMPFIXTURE_H_
