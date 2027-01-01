// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "test/support/fakes/DimmingCubeFake.h"

#include <gtest/gtest.h>
#include <utl/status.h>

#include "ledcube/Error.h"

namespace firmware {
namespace {

/*!
 * Test that a new cube runs at full brightness, as the firmware starts it.
 */
TEST(DimmingCubeFakeTest, StartsRunningAtFullBrightness) {
  DimmingCubeFake const cube;

  EXPECT_TRUE(cube.running);
  EXPECT_EQ(cube.brightness, 255u);
}

/*!
 * Test that the cube stops and starts again.
 */
TEST(DimmingCubeFakeTest, StopsAndStartsAgain) {
  DimmingCubeFake cube;

  EXPECT_EQ(cube.Stop(), utl::Status::Ok());
  EXPECT_FALSE(cube.running);
  EXPECT_EQ(cube.Start(), utl::Status::Ok());
  EXPECT_TRUE(cube.running);
}

/*!
 * Test that the cube keeps the brightness set.
 */
TEST(DimmingCubeFakeTest, KeepsTheBrightnessSet) {
  DimmingCubeFake cube;

  EXPECT_EQ(cube.SetBrightness(100u), utl::Status::Ok());

  EXPECT_EQ(cube.brightness, 100u);
}

/*!
 * Test that a cube that runs refuses to start, as LedCube does.
 */
TEST(DimmingCubeFakeTest, RefusesToStartWhileItRuns) {
  DimmingCubeFake cube;

  EXPECT_EQ(cube.Start(), ledcube::Error::kWrongState);

  EXPECT_TRUE(cube.running);
}

/*!
 * Test that a cube that is stopped refuses to stop, as LedCube does.
 */
TEST(DimmingCubeFakeTest, RefusesToStopWhileItIsStopped) {
  DimmingCubeFake cube;
  ASSERT_EQ(cube.Stop(), utl::Status::Ok());

  EXPECT_EQ(cube.Stop(), ledcube::Error::kWrongState);

  EXPECT_FALSE(cube.running);
}

}  // namespace
}  // namespace firmware
