// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "test/support/fakes/CubeFake.h"

#include <gtest/gtest.h>
#include <utl/status.h>

#include "ledcube/Error.h"
#include "ledcube/Frame.h"
#include "ledcube/picture/Picture.h"

namespace ledcube {
namespace {

/*!
 * Test that a new cube runs and has no frame waiting or marked, as LedCube
 * after Start().
 */
TEST(CubeFakeTest, StartsRunningWithNoFrameWaiting) {
  CubeFake const cube{};

  EXPECT_TRUE(cube.running);
  EXPECT_FALSE(cube.waiting);
  EXPECT_EQ(cube.frames_marked, 0u);
}

/*!
 * Test that Draw() hands the drawing the cube's own frame, which then keeps
 * what was drawn.
 */
TEST(CubeFakeTest, LendsItsFrameToADrawing) {
  CubeFake cube{};

  EXPECT_EQ(cube.Draw([](Frame& frame) { frame.SetVoxel(1, 2, 3); }),
            utl::Status::Ok());

  EXPECT_EQ(cube.frame.GetVoxel(1, 2, 3), 1u);
}

/*!
 * Test that the cube that shows pictures hands the drawing its own picture,
 * which then keeps the level drawn.
 */
TEST(CubeFakeTest, LendsItsPictureToADrawing) {
  PictureCubeFake cube{};

  EXPECT_EQ(
      cube.Draw([](Picture& picture) { picture.SetVoxel(1, 2, 3, Pen{5u}); }),
      utl::Status::Ok());

  EXPECT_EQ(cube.frame.GetVoxel(1, 2, 3), 5u);
}

/*!
 * Test that the cube that shows pictures lays a drawing of one bit at the full
 * level, as LedCube does: the voxel lit before at level 2 and the one drawn.
 */
TEST(CubeFakeTest, LaysADrawingOfOneBitOnItsPictureAtTheFullLevel) {
  PictureCubeFake cube{};
  cube.frame.SetVoxel(4, 4, 4, Pen{2u});

  EXPECT_EQ(cube.Draw([](Frame& frame) { frame.SetVoxel(1, 2, 3); }),
            utl::Status::Ok());

  EXPECT_EQ(cube.frame.GetVoxel(1, 2, 3), kMaxLevel);
  EXPECT_EQ(cube.frame.GetVoxel(4, 4, 4), kMaxLevel);
}

/*!
 * Test that a frame marked ready is shown before the next is drawn, as with
 * LedCube.
 *
 * - SetNextFrameReady() marks the frame waiting and counts it.
 * - Draw() then refuses with kWrongState, calls no drawing and leaves the
 *   frame as it was.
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

/*!
 * Test that a cube that was stopped refuses with kWrongState to mark a frame:
 * it has nothing to show one on, so none is marked.
 */
TEST(CubeFakeTest, RefusesToMarkAFrameWhenNotRunning) {
  CubeFake cube{};
  cube.running = false;

  EXPECT_EQ(cube.SetNextFrameReady(), Error::kWrongState);

  EXPECT_FALSE(cube.waiting);
  EXPECT_EQ(cube.frames_marked, 0u);
}

}  // namespace
}  // namespace ledcube
