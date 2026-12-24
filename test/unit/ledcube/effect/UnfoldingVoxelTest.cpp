// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/effect/UnfoldingVoxel.h"

#include <gtest/gtest.h>

#include "ledcube/Frame.h"
#include "ledcube/animation/Animation.h"
#include "test/support/frames.h"
#include "test/support/stepping.h"

namespace ledcube {
namespace {

/*!
 * Test that UnfoldingVoxel has the members a Player calls, of the types
 * Animation.h names, as the compiler checks.
 */
TEST(UnfoldingVoxelTest, MeetsTheContractOfAnAnimation) {
  static_assert(internal::IsAnimation<UnfoldingVoxel>::kValue,
                "UnfoldingVoxel is an animation a Player can play");
}

/*!
 * Test that the voxel at 0, 0, 0 is a line along x after 7 steps, the bottom
 * layer after 14 and the whole cube after 21.
 */
TEST(UnfoldingVoxelTest, IsDrawnOutToALineAPlaneAndTheCube) {
  UnfoldingVoxel effect;
  Frame voxel;
  Frame line;
  Frame plane;
  Frame cube;

  effect.Draw(voxel);
  StepBy(effect, 7u);
  effect.Draw(line);
  StepBy(effect, 7u);
  effect.Draw(plane);
  StepBy(effect, 7u);
  effect.Draw(cube);

  EXPECT_EQ(CountLit(voxel), 1u);
  EXPECT_EQ(voxel.GetVoxel(0u, 0u, 0u), 1u);
  EXPECT_EQ(CountLit(line), 8u);
  EXPECT_EQ(line.GetVoxelsX(0u, 0u), 0xFFu);
  EXPECT_EQ(CountLit(plane), 64u);
  EXPECT_EQ(LitLayers(plane), 0x01u);
  EXPECT_EQ(CountLit(cube), 512u);
}

/*!
 * Test that it is the bottom layer again after 28 steps and the voxel after 42.
 */
TEST(UnfoldingVoxelTest, IsDrawnInAgain) {
  UnfoldingVoxel effect;
  Frame plane;
  Frame voxel;

  StepBy(effect, 28u);
  effect.Draw(plane);
  StepBy(effect, 14u);
  effect.Draw(voxel);

  EXPECT_EQ(CountLit(plane), 64u);
  EXPECT_EQ(CountLit(voxel), 1u);
}

/*!
 * Test that it is done after 42 steps and not a step before, and stays as it
 * is then.
 */
TEST(UnfoldingVoxelTest, IsDoneAfter42Steps) {
  UnfoldingVoxel effect;
  StepBy(effect, 41u);
  bool const done_before{effect.IsDone()};
  Frame end;
  Frame later;

  effect.Step();
  bool const done{effect.IsDone()};
  effect.Draw(end);
  StepBy(effect, 3u);
  effect.Draw(later);

  EXPECT_FALSE(done_before);
  EXPECT_TRUE(done);
  EXPECT_TRUE(effect.IsDone());
  EXPECT_EQ(CountDiffering(end, later), 0u);
}

/*!
 * Test that 5 steps in it draws the same on a frame with every voxel lit as on
 * a dark one.
 */
TEST(UnfoldingVoxelTest, DarkensTheFrameFirst) {
  UnfoldingVoxel effect;
  StepBy(effect, 5u);
  Frame dark;
  Frame lit;
  lit.SetVoxels();

  effect.Draw(dark);
  effect.Draw(lit);

  EXPECT_EQ(CountDiffering(dark, lit), 0u);
}

/*!
 * Test that a step takes 50 ms where it is made with no time of its own.
 */
TEST(UnfoldingVoxelTest, StepsEach50Milliseconds) {
  UnfoldingVoxel const effect;

  EXPECT_EQ(effect.GetMillisecondsPerStep(), 50u);
}

/*!
 * Test that a step takes the time it is made with.
 */
TEST(UnfoldingVoxelTest, StepsEachTimeItIsMadeWith) {
  UnfoldingVoxel const effect{25u};

  EXPECT_EQ(effect.GetMillisecondsPerStep(), 25u);
}

}  // namespace
}  // namespace ledcube
