// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later
//
// What the tests of test/unit/ledcube/effect/RollingCubeTest.cpp share.

#ifndef LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_EFFECT_ROLLINGCUBEFIXTURE_H_
#define LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_EFFECT_ROLLINGCUBEFIXTURE_H_

#include <gtest/gtest.h>
#include <stdint.h>
#include <utl/bit.h>

#include "ledcube/Frame.h"

namespace ledcube {

class RollingCubeTest : public ::testing::Test {};

// The quarters of the floor, 0 to 3, x in bit 0 and y in bit 1, that `frame`
// lights whole.
inline uint8_t QuartersCovered(Frame const& frame) {
  uint8_t quarters{0u};
  for (uint8_t quarter{0u}; quarter < 4u; quarter++) {
    auto const right{static_cast<uint8_t>((quarter % 2u) * 4u)};
    auto const back{static_cast<uint8_t>((quarter / 2u) * 4u)};
    uint8_t lit{0u};
    for (uint8_t y{0u}; y < 4u; y++) {
      for (uint8_t x{0u}; x < 4u; x++) {
        lit = static_cast<uint8_t>(
            lit + frame.GetVoxel(static_cast<uint8_t>(right + x),
                                 static_cast<uint8_t>(back + y), 0u));
      }
    }
    if (lit == 16u) {
      quarters = utl::Bit<uint8_t>::SetBit(quarters, quarter);
    }
  }
  return quarters;
}

}  // namespace ledcube

#endif  // LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_EFFECT_ROLLINGCUBEFIXTURE_H_
