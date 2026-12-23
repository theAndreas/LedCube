// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/effect/DiagonalPlane.h"

#include <gtest/gtest.h>
#include <stdint.h>

#include "ledcube/Frame.h"
#include "ledcube/animation/Animation.h"
#include "test/support/fixtures/unit/ledcube/effect/DiagonalPlaneFixture.h"
#include "test/support/frames.h"

namespace ledcube {
namespace {

/*!
 * Test that DiagonalPlane has the members a Player calls, of the types
 * Animation.h names, as the compiler checks.
 */
TEST(DiagonalPlaneTest, MeetsTheContractOfAnAnimation) {
  static_assert(internal::IsAnimation<DiagonalPlane>::kValue,
                "DiagonalPlane is an animation a Player can play");
}

/*!
 * Test that before a step the plane is the voxel at 0, 0, 0 alone, on a
 * frame it darkens first.
 */
TEST(DiagonalPlaneTest, StartsAsTheVoxelAtZero) {
  DiagonalPlane const plane;
  Frame frame;
  frame.SetVoxels();

  plane.Draw(frame);

  EXPECT_EQ(CountLit(frame), 1u);
  EXPECT_EQ(frame.GetVoxel(0, 0, 0), 1u);
}

/*!
 * Test that at step 7 the plane is the 36 voxels whose sum is 7.
 *
 * - The corners 7, 0, 0 and 0, 0, 7 and the voxel at 2, 2, 3 are lit.
 * - The voxel at 1, 1, 1, of a sum of 3, is dark.
 */
TEST(DiagonalPlaneTest, LightsTheVoxelsOfTheSameSum) {
  DiagonalPlane plane;
  StepBy(plane, 7u);
  Frame frame;

  plane.Draw(frame);

  EXPECT_EQ(CountLit(frame), 36u);
  EXPECT_EQ(frame.GetVoxel(7, 0, 0), 1u);
  EXPECT_EQ(frame.GetVoxel(0, 0, 7), 1u);
  EXPECT_EQ(frame.GetVoxel(2, 2, 3), 1u);
  EXPECT_EQ(frame.GetVoxel(1, 1, 1), 0u);
}

/*!
 * Test that at step 10 the plane leaves out the voxels whose z would lie
 * beyond the cube: 48 of a sum of 10, not the 66 of a plane without bounds.
 */
TEST(DiagonalPlaneTest, StaysWithinTheCube) {
  DiagonalPlane plane;
  StepBy(plane, 10u);
  Frame frame;

  plane.Draw(frame);

  EXPECT_EQ(CountLit(frame), 48u);
}

/*!
 * Test that at step 21 the plane is the voxel at 7, 7, 7 alone, the opposite
 * corner.
 */
TEST(DiagonalPlaneTest, ReachesTheOppositeCorner) {
  DiagonalPlane plane;
  StepBy(plane, 21u);
  Frame frame;

  plane.Draw(frame);

  EXPECT_EQ(CountLit(frame), 1u);
  EXPECT_EQ(frame.GetVoxel(7, 7, 7), 1u);
}

/*!
 * Test that it is done at step 42, back at 0, 0, 0, and not at step 41.
 *
 * - After step 41, it is not done.
 * - After step 42, it is, and lights the voxel at 0, 0, 0 alone.
 */
TEST(DiagonalPlaneTest, IsDoneOnceBackAtZero) {
  DiagonalPlane plane;
  StepBy(plane, 41u);
  ASSERT_FALSE(plane.IsDone());
  Frame frame;

  plane.Step();
  plane.Draw(frame);

  EXPECT_TRUE(plane.IsDone());
  EXPECT_EQ(CountLit(frame), 1u);
  EXPECT_EQ(frame.GetVoxel(0, 0, 0), 1u);
}

/*!
 * Test that a step takes 50 ms where it is made with no time of its own.
 */
TEST(DiagonalPlaneTest, StepsEach50Milliseconds) {
  DiagonalPlane const effect{};

  EXPECT_EQ(effect.GetMillisecondsPerStep(), 50u);
}

/*!
 * Test that a step takes the time it is made with.
 */
TEST(DiagonalPlaneTest, StepsEachTimeItIsMadeWith) {
  DiagonalPlane const effect{25u};

  EXPECT_EQ(effect.GetMillisecondsPerStep(), 25u);
}

/*!
 * Test that steps past its end leave the voxel at 0, 0, 0.
 */
TEST(DiagonalPlaneTest, StaysAtItsEnd) {
  DiagonalPlane plane;
  StepBy(plane, 50u);
  Frame frame;

  plane.Draw(frame);

  EXPECT_TRUE(plane.IsDone());
  EXPECT_EQ(CountLit(frame), 1u);
  EXPECT_EQ(frame.GetVoxel(0, 0, 0), 1u);
}

}  // namespace
}  // namespace ledcube
