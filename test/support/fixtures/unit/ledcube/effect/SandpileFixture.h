// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later
//
// What the tests of test/unit/ledcube/effect/SandpileTest.cpp share.

#ifndef LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_EFFECT_SANDPILEFIXTURE_H_
#define LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_EFFECT_SANDPILEFIXTURE_H_

#include <gtest/gtest.h>
#include <stdint.h>

#include "ledcube/Frame.h"
#include "ledcube/effect/Sandpile.h"
#include "ledcube/effect/random.h"

namespace ledcube {

// Each test seeds the effects with 1, so that it knows their chance.
class SandpileTest : public ::testing::Test {
 protected:
  void SetUp() override { SeedEffects(1u); }
};

// The grains of all columns of `heights`.
inline uint16_t CountGrains(internal::SandHeights const& heights) {
  uint16_t grains{0u};
  for (auto const& row : heights) {
    for (uint8_t const height : row) {
      grains = static_cast<uint16_t>(grains + height);
    }
  }
  return grains;
}

// The columns of `frame` lit from the bottom to the top, as voxels of the
// bottom layer.
inline Frame FullColumnsOf(Frame const& frame) {
  Frame full;
  for (uint8_t y{0u}; y < kLedsPerSide; y++) {
    for (uint8_t x{0u}; x < kLedsPerSide; x++) {
      full.WriteVoxel(x, y, 0u, frame.GetVoxelsZ(x, y) == 0xFFu);
    }
  }
  return full;
}

}  // namespace ledcube

#endif  // LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_EFFECT_SANDPILEFIXTURE_H_
