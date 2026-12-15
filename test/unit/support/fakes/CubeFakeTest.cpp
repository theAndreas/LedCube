// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "test/support/fakes/CubeFake.h"

#include <gtest/gtest.h>
#include <utl/status.h>

#include "ledcube/Error.h"
#include "ledcube/Frame.h"

namespace ledcube {
namespace {

// Tests that a new cube runs and has no frame waiting, as LedCube after
// Start().
TEST(CubeFakeTest, StartsRunningWithNoFrameWaiting) {
  CubeFake const cube{};

  EXPECT_TRUE(cube.running);
  EXPECT_FALSE(cube.waiting);
  EXPECT_EQ(cube.frames_marked, 0u);
}

// Tests that Draw() hands the drawing the cube's own frame, which it then
// keeps.
TEST(CubeFakeTest, LendsItsFrameToADrawing) {
  CubeFake cube{};

  EXPECT_EQ(cube.Draw([](Frame& frame) { frame.SetVoxelFast(1, 2, 3); }),
            utl::Status::Ok());

  EXPECT_EQ(cube.frame.GetVoxelFast(1, 2, 3), 1u);
}

/*
 * Tests that a frame marked ready is shown before the next is drawn, as with
 * LedCube:
 * - SetNextFrameReady() marks the frame waiting and counts it.
 * - Draw() then refuses with kWrongState and leaves the frame as it was.
 */
TEST(CubeFakeTest, RefusesToDrawWhileAFrameWaits) {
  CubeFake cube{};
  ASSERT_EQ(cube.SetNextFrameReady(), utl::Status::Ok());

  bool drawn{false};
  utl::Status const status{
      cube.Draw([&drawn](Frame& /*frame*/) { drawn = true; })};

  EXPECT_TRUE(cube.waiting);
  EXPECT_EQ(cube.frames_marked, 1u);
  EXPECT_EQ(status, Error::kWrongState);
  EXPECT_FALSE(drawn);
}

// Tests a cube that was stopped: it has nothing to show a frame on, so none is
// marked.
TEST(CubeFakeTest, RefusesToMarkAFrameWhenNotRunning) {
  CubeFake cube{};
  cube.running = false;

  EXPECT_EQ(cube.SetNextFrameReady(), Error::kWrongState);

  EXPECT_FALSE(cube.waiting);
  EXPECT_EQ(cube.frames_marked, 0u);
}

}  // namespace
}  // namespace ledcube
