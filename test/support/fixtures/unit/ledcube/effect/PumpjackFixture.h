// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later
//
// What the tests of test/unit/ledcube/effect/PumpjackTest.cpp share.

#ifndef LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_EFFECT_PUMPJACKFIXTURE_H_
#define LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_EFFECT_PUMPJACKFIXTURE_H_

#include <gtest/gtest.h>
#include <stdint.h>

#include "ledcube/Frame.h"

namespace ledcube {

class PumpjackTest : public ::testing::Test {};

// The highest layer that `frame` lights at `x`; 0 where it lights none.
inline uint8_t HighestLayerAtX(Frame const& frame, uint8_t x) {
  uint8_t z{kLastCoordinate};
  while ((z > 0u) && (frame.GetVoxelsY(x, z) == 0u)) {
    z--;
  }
  return z;
}

}  // namespace ledcube

#endif  // LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_EFFECT_PUMPJACKFIXTURE_H_
