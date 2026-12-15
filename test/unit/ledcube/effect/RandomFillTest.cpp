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

// Tests, where the compiler checks it, that it has the members a Player calls,
// of the types Animation.h names.
TEST_F(RandomFillTest, MeetsTheContractOfAnAnimation) {
  static_assert(internal::IsAnimation<RandomFill>::kValue,
                "RandomFill is an animation a Player can play");
}

// Tests a frame lit in full before the first step, of which none stays lit.
TEST_F(RandomFillTest, StartsDark) {
  RandomFill const fill;
  Frame frame;
  frame.SetVoxels();

  fill.Draw(frame);

  EXPECT_EQ(CountLit(frame), 0u);
}

// Tests the first step of seed 1: the first 8 voxels of the order from 138 lit.
TEST_F(RandomFillTest, LightsEightVoxelsAStepInTheirOrder) {
  RandomFill fill;
  StepBy(fill, 1u);
  Frame frame;

  fill.Draw(frame);

  EXPECT_EQ(CountLit(frame), 8u);
  EXPECT_EQ(frame.GetVoxelFast(2, 1, 2), 1u);
  EXPECT_EQ(frame.GetVoxelFast(5, 0, 1), 1u);
  EXPECT_EQ(frame.GetVoxelFast(3, 7, 4), 1u);
}

// Tests step 63: 504 voxels lit, but not the voxel 0, which an order gives
// last.
TEST_F(RandomFillTest, LightsTheVoxelZeroLast) {
  RandomFill fill;
  StepBy(fill, 63u);
  Frame frame;

  fill.Draw(frame);

  EXPECT_EQ(CountLit(frame), 504u);
  EXPECT_EQ(frame.GetVoxelFast(0, 0, 0), 0u);
}

// Tests step 64, which lights the last 8 of the 512 voxels.
TEST_F(RandomFillTest, IsFullAfter64Steps) {
  RandomFill fill;
  StepBy(fill, 64u);
  Frame frame;

  fill.Draw(frame);

  EXPECT_EQ(CountLit(frame), 512u);
}

// Tests step 65 of seed 1, the first of the darkening: 8 voxels dark, in the
// order from 145.
TEST_F(RandomFillTest, DarkensEightVoxelsAStepInAnotherOrder) {
  RandomFill fill;
  StepBy(fill, 65u);
  Frame frame;

  fill.Draw(frame);

  EXPECT_EQ(CountLit(frame), 504u);
  EXPECT_EQ(frame.GetVoxelFast(1, 2, 2), 0u);
  EXPECT_EQ(frame.GetVoxelFast(1, 1, 3), 0u);
  EXPECT_EQ(frame.GetVoxelFast(2, 1, 2), 1u);
}

// Tests step 127, the last before every voxel is dark again.
TEST_F(RandomFillTest, IsNotDoneBeforeItIsDark) {
  RandomFill fill;

  StepBy(fill, 127u);

  EXPECT_FALSE(fill.IsDone());
}

// Tests step 128, which darkens the last 8 voxels.
TEST_F(RandomFillTest, IsDoneOnceDarkAgain) {
  RandomFill fill;
  StepBy(fill, 128u);
  Frame frame;

  fill.Draw(frame);

  EXPECT_TRUE(fill.IsDone());
  EXPECT_EQ(CountLit(frame), 0u);
}

// Tests steps past its end, which leave the cube dark.
TEST_F(RandomFillTest, StaysAtItsEnd) {
  RandomFill fill;
  StepBy(fill, 140u);
  Frame frame;

  fill.Draw(frame);

  EXPECT_TRUE(fill.IsDone());
  EXPECT_EQ(CountLit(frame), 0u);
}

// Tests the time of a step, also where the compiler computes it.
TEST_F(RandomFillTest, StepsEach30Milliseconds) {
  static_assert(RandomFill::GetMillisecondsPerStep() == 30u, "30 ms");
  EXPECT_EQ(RandomFill::GetMillisecondsPerStep(), 30u);
}

// Tests a frame lit in full once done: it draws the dark cube by darkening it,
// not by darkening each voxel.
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
