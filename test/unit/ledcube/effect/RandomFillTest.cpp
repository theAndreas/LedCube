// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/effect/RandomFill.h"

#include <gtest/gtest.h>
#include <stdint.h>

#include "ledcube/Frame.h"
#include "ledcube/animation/Animation.h"
#include "test/support/fixtures/unit/ledcube/effect/RandomFillFixture.h"
#include "test/support/frames.h"

namespace ledcube {
namespace {

/*!
 * Test that RandomFill has the members a Player calls, of the types
 * Animation.h names, as the compiler checks.
 */
TEST_F(RandomFillTest, MeetsTheContractOfAnAnimation) {
  static_assert(internal::IsAnimation<RandomFill>::kValue,
                "RandomFill is an animation a Player can play");
}

/*!
 * Test that a frame lit in full before the first step keeps none of its
 * voxels lit.
 */
TEST_F(RandomFillTest, StartsDark) {
  RandomFill const fill;
  Frame frame;
  frame.SetVoxels();

  fill.Draw(frame);

  EXPECT_EQ(CountLit(frame), 0u);
}

/*!
 * Test that the first step of seed 1 lights the first 8 voxels of the order
 * from 138.
 */
TEST_F(RandomFillTest, LightsEightVoxelsAStepInTheirOrder) {
  RandomFill fill;
  StepBy(fill, 1u);
  Frame frame;

  fill.Draw(frame);

  EXPECT_EQ(CountLit(frame), 8u);
  EXPECT_EQ(frame.GetVoxel(2, 1, 2), 1u);
  EXPECT_EQ(frame.GetVoxel(5, 0, 1), 1u);
  EXPECT_EQ(frame.GetVoxel(3, 7, 4), 1u);
}

/*!
 * Test that at step 63, with 504 voxels lit, the voxel 0, which an order
 * gives last, is still dark.
 */
TEST_F(RandomFillTest, LightsTheVoxelZeroLast) {
  RandomFill fill;
  StepBy(fill, 63u);
  Frame frame;

  fill.Draw(frame);

  EXPECT_EQ(CountLit(frame), 504u);
  EXPECT_EQ(frame.GetVoxel(0, 0, 0), 0u);
}

/*!
 * Test that step 64 lights the last 8 of the 512 voxels.
 */
TEST_F(RandomFillTest, IsFullAfter64Steps) {
  RandomFill fill;
  StepBy(fill, 64u);
  Frame frame;

  fill.Draw(frame);

  EXPECT_EQ(CountLit(frame), 512u);
}

/*!
 * Test that step 65 of seed 1, the first of the darkening, darkens 8 voxels
 * in the order from 145.
 */
TEST_F(RandomFillTest, DarkensEightVoxelsAStepInAnotherOrder) {
  RandomFill fill;
  StepBy(fill, 65u);
  Frame frame;

  fill.Draw(frame);

  EXPECT_EQ(CountLit(frame), 504u);
  EXPECT_EQ(frame.GetVoxel(1, 2, 2), 0u);
  EXPECT_EQ(frame.GetVoxel(1, 1, 3), 0u);
  EXPECT_EQ(frame.GetVoxel(2, 1, 2), 1u);
}

/*!
 * Test that it is not done at step 127, the last before every voxel is dark
 * again.
 */
TEST_F(RandomFillTest, IsNotDoneBeforeItIsDark) {
  RandomFill fill;

  StepBy(fill, 127u);

  EXPECT_FALSE(fill.IsDone());
}

/*!
 * Test that step 128, which darkens the last 8 voxels, leaves it done.
 */
TEST_F(RandomFillTest, IsDoneOnceDarkAgain) {
  RandomFill fill;
  StepBy(fill, 128u);
  Frame frame;

  fill.Draw(frame);

  EXPECT_TRUE(fill.IsDone());
  EXPECT_EQ(CountLit(frame), 0u);
}

/*!
 * Test that steps past its end leave the cube dark.
 */
TEST_F(RandomFillTest, StaysAtItsEnd) {
  RandomFill fill;
  StepBy(fill, 140u);
  Frame frame;

  fill.Draw(frame);

  EXPECT_TRUE(fill.IsDone());
  EXPECT_EQ(CountLit(frame), 0u);
}

/*!
 * Test that a step takes 30 ms where it is made with no time of its own.
 */
TEST_F(RandomFillTest, StepsEach30Milliseconds) {
  RandomFill const effect{};

  EXPECT_EQ(effect.GetMillisecondsPerStep(), 30u);
}

/*!
 * Test that a step takes the time it is made with.
 */
TEST_F(RandomFillTest, StepsEachTimeItIsMadeWith) {
  RandomFill const effect{25u};

  EXPECT_EQ(effect.GetMillisecondsPerStep(), 25u);
}

/*!
 * Test that once done it darkens a frame lit in full: it draws the dark cube
 * by darkening the frame, not by darkening each voxel.
 */
TEST_F(RandomFillTest, DrawsTheDarkCubeOnceDone) {
  RandomFill fill;
  StepBy(fill, 128u);
  Frame frame;
  frame.SetVoxels();

  fill.Draw(frame);

  EXPECT_EQ(CountLit(frame), 0u);
}

}  // namespace
}  // namespace ledcube
