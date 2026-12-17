// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later
//
// What the tests of test/unit/ledcube/effect/DropsTest.cpp share.

#ifndef LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_EFFECT_DROPSFIXTURE_H_
#define LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_EFFECT_DROPSFIXTURE_H_

#include <gtest/gtest.h>
#include <stdint.h>

#include "ledcube/Frame.h"
#include "ledcube/effect/Drops.h"
#include "ledcube/effect/random.h"

namespace ledcube::internal {

inline void StepBy(Drops& drops, uint8_t steps) {
  for (uint8_t i{0u}; i < steps; i++) {
    drops.Step();
  }
}

// The drops in the cube, a voxel each.
inline Frame DrawnFrom(Drops const& drops) {
  Frame frame;
  drops.ForEachInCube([&frame](Voxel const& drop) {
    frame.SetVoxelFast(drop.x, drop.y, drop.z);
  });
  return frame;
}

inline uint8_t CountedIn(Drops const& drops) {
  uint8_t count{0u};
  drops.ForEachInCube(
      [&count](Voxel const&) { count = static_cast<uint8_t>(count + 1u); });
  return count;
}

/*
 * Each test seeds the effects with 1: three steps in, the first drop is at
 * (1, 7, 5) and the second has just come in at (0, 3, 7), the other ten still
 * above the cube.
 */
class DropsTest : public ::testing::Test {
 protected:
  void SetUp() override { SeedEffects(1u); }
};

}  // namespace ledcube::internal

#endif  // LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_EFFECT_DROPSFIXTURE_H_
