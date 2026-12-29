// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later
//
// What the tests of test/unit/ledcube/effect/MetronomeTest.cpp share.

#ifndef LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_EFFECT_METRONOMEFIXTURE_H_
#define LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_EFFECT_METRONOMEFIXTURE_H_

#include <gtest/gtest.h>
#include <stdint.h>

#include "ledcube/Frame.h"

namespace ledcube {

class MetronomeTest : public ::testing::Test {};

// The lowest layer of the weight in `frame`, above the foot at y 2.
inline uint8_t LayerOfTheWeight(Frame const& frame) {
  uint8_t z{1u};
  while ((z < kLastCoordinate) && (frame.GetVoxelsX(2u, z) == 0u)) {
    z++;
  }
  return z;
}

}  // namespace ledcube

#endif  // LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_EFFECT_METRONOMEFIXTURE_H_
