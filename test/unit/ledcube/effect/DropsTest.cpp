// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/effect/Drops.h"

#include <gtest/gtest.h>
#include <stdint.h>

#include "ledcube/Frame.h"
#include "ledcube/effect/random.h"

namespace ledcube::internal {
namespace {

void StepBy(Drops& drops, uint8_t steps) {
  for (uint8_t i{0u}; i < steps; i++) {
    drops.Step();
  }
}

// The drops in the cube, a voxel each.
Frame DrawnFrom(Drops const& drops) {
  Frame frame;
  drops.ForEachInCube([&frame](Voxel const& drop) {
    frame.SetVoxelFast(drop.x, drop.y, drop.z);
  });
  return frame;
}

uint8_t CountedIn(Drops const& drops) {
  uint8_t count{0u};
  drops.ForEachInCube(
      [&count](Voxel const&) { count = static_cast<uint8_t>(count + 1u); });
  return count;
}

// Each test seeds the effects with 1: three steps in, the first drop is at
// (1, 7, 5) and the second has just come in at (0, 3, 7), the other ten still
// above the cube.
class DropsTest : public ::testing::Test {
 protected:
  void SetUp() override { SeedEffects(1u); }
};

TEST_F(DropsTest, VisitsNoDropBeforeTheFirstStep) {
  Drops const drops;

  EXPECT_EQ(CountedIn(drops), 0u);
}

TEST_F(DropsTest, VisitsOnlyTheDropsInTheCube) {
  Drops drops;
  StepBy(drops, 3u);

  EXPECT_EQ(CountedIn(drops), 2u);
}

TEST_F(DropsTest, VisitsEachAtItsColumnAndHeight) {
  Drops drops;
  StepBy(drops, 3u);

  Frame const frame{DrawnFrom(drops)};

  EXPECT_EQ(frame.GetVoxelFast(1, 7, 5), 1u);
  EXPECT_EQ(frame.GetVoxelFast(0, 3, 7), 1u);
}

TEST_F(DropsTest, LetsEachFallALayerAStep) {
  Drops drops;
  StepBy(drops, 4u);

  Frame const frame{DrawnFrom(drops)};

  EXPECT_EQ(frame.GetVoxelFast(1, 7, 4), 1u);
  EXPECT_EQ(frame.GetVoxelFast(0, 3, 6), 1u);
}

}  // namespace
}  // namespace ledcube::internal
