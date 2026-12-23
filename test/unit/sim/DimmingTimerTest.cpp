// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "sim/DimmingTimer.h"

#include <gtest/gtest.h>
#include <utl/status.h>

#include "test/support/fixtures/unit/sim/DimmingTimerFixture.h"

namespace ledcube::sim {
namespace {

/*!
 * Test that the timer starts at the full brightness of OeTimer, 255.
 */
TEST_F(DimmingTimerTest, StartsAtTheFullBrightness) {
  EXPECT_EQ(DimmingTimer::Brightness(), 255u);
}

/*!
 * Test that the level a cube sets through the timer is the one it gives.
 */
TEST_F(DimmingTimerTest, KeepsTheLevelTheCubeSets) {
  DimmingSimulation simulation;
  StartCube(simulation);

  EXPECT_EQ(simulation.cube().SetBrightness(100), utl::Status::Ok());

  EXPECT_EQ(DimmingTimer::Brightness(), 100u);
}

/*!
 * Test that a cube at level 1, the darkest but dark, shows a voxel drawn, as
 * the timer shows each layer at once.
 */
TEST_F(DimmingTimerTest, ShowsALayerAtADarkLevel) {
  DimmingSimulation simulation;
  StartCube(simulation);
  ASSERT_EQ(simulation.cube().SetBrightness(1), utl::Status::Ok());

  DrawAVoxel(simulation);

  EXPECT_EQ(simulation.Look().GetVoxel(1, 2, 7), 1);
}

/*!
 * Test that a cube at level 0 shows no voxel it draws.
 */
TEST_F(DimmingTimerTest, ShowsNothingAtLevel0) {
  DimmingSimulation simulation;
  StartCube(simulation);
  ASSERT_EQ(simulation.cube().SetBrightness(0), utl::Status::Ok());

  DrawAVoxel(simulation);

  EXPECT_EQ(simulation.Look().GetVoxel(1, 2, 7), 0);
}

}  // namespace
}  // namespace ledcube::sim
