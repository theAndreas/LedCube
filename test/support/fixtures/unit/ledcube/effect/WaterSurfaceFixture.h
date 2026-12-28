// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later
//
// What the tests of test/unit/ledcube/effect/WaterSurfaceTest.cpp share.

#ifndef LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_EFFECT_WATERSURFACEFIXTURE_H_
#define LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_EFFECT_WATERSURFACEFIXTURE_H_

#include <gtest/gtest.h>
#include <stdint.h>

#include "ledcube/Frame.h"
#include "ledcube/effect/WaterSurface.h"
#include "ledcube/effect/random.h"

namespace ledcube {

// Each test seeds the effects with 1, so that it knows their chance.
class WaterSurfaceTest : public ::testing::Test {
 protected:
  void SetUp() override { SeedEffects(1u); }
};

// Water at rest but for the column at x and y of `column`, held at `height`.
inline internal::Water HeldAt(Voxel column, int16_t height) {
  internal::Water water{};
  water.heights[column.y][column.x] = height;
  water.before[column.y][column.x] = height;
  return water;
}

// Water whose every column rose from as far below its level to `height` in the
// last step.
inline internal::Water RisenTo(int16_t height) {
  internal::Water water{};
  for (auto& row : water.heights) {
    row.fill(height);
  }
  for (auto& row : water.before) {
    row.fill(static_cast<int16_t>(-height));
  }
  return water;
}

inline void MoveOnBy(internal::Water& water, uint16_t steps) {
  for (uint16_t i{0u}; i < steps; i++) {
    internal::MoveOn(water);
  }
}

}  // namespace ledcube

#endif  // LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_EFFECT_WATERSURFACEFIXTURE_H_
