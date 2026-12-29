// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later
//
// What the tests of test/unit/ledcube/effect/SailboatTest.cpp share.

#ifndef LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_EFFECT_SAILBOATFIXTURE_H_
#define LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_EFFECT_SAILBOATFIXTURE_H_

#include <gtest/gtest.h>
#include <stdint.h>

#include "ledcube/Frame.h"

namespace ledcube {

class SailboatTest : public ::testing::Test {};

// The height of the highest voxel lit in the column at `x` and `y`, 1 for one
// in the lowest layer; 0 for a dark column.
inline uint8_t HighestAt(Frame const& frame, uint8_t x, uint8_t y) {
  uint8_t highest{0u};
  for (uint8_t z{0u}; z < kLedsPerSide; z++) {
    if (frame.GetVoxel(x, y, z) != 0u) {
      highest = static_cast<uint8_t>(z + 1u);
    }
  }
  return highest;
}

}  // namespace ledcube

#endif  // LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_EFFECT_SAILBOATFIXTURE_H_
