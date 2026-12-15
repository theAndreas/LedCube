// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/effect/RandomFill.h"

#include <gtest/gtest.h>
#include <stdint.h>

#include "ledcube/Frame.h"
#include "ledcube/animation/Animation.h"
#include "ledcube/effect/random.h"

namespace ledcube {
namespace {

static_assert(internal::IsAnimation<RandomFill>::kValue,
              "RandomFill is an animation a Player can play");

void StepBy(RandomFill& fill, uint8_t steps) {
  for (uint8_t i{0u}; i < steps; i++) {
    fill.Step();
  }
}

uint16_t CountLit(Frame const& frame) {
  uint16_t lit{0u};
  for (uint8_t z{0u}; z < kLedsPerSide; z++) {
    for (uint8_t y{0u}; y < kLedsPerSide; y++) {
      for (uint8_t x{0u}; x < kLedsPerSide; x++) {
        lit = static_cast<uint16_t>(lit + frame.GetVoxelFast(x, y, z));
      }
    }
  }
  return lit;
}

// Each test seeds the effects with 1: the cube fills from the LFSR's 138 and
// empties from its 145.
class RandomFillTest : public ::testing::Test {
 protected:
  void SetUp() override { SeedEffects(1u); }
};

TEST_F(RandomFillTest, StartsDark) {
  RandomFill const fill;
  Frame frame;
  frame.SetVoxels();

  fill.Draw(frame);

  EXPECT_EQ(CountLit(frame), 0u);
}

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

TEST_F(RandomFillTest, LightsTheVoxelZeroLast) {
  RandomFill fill;
  StepBy(fill, 63u);
  Frame frame;

  fill.Draw(frame);

  EXPECT_EQ(CountLit(frame), 504u);
  EXPECT_EQ(frame.GetVoxelFast(0, 0, 0), 0u);
}

TEST_F(RandomFillTest, IsFullAfter64Steps) {
  RandomFill fill;
  StepBy(fill, 64u);
  Frame frame;

  fill.Draw(frame);

  EXPECT_EQ(CountLit(frame), 512u);
}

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

TEST_F(RandomFillTest, IsNotDoneBeforeItIsDark) {
  RandomFill fill;

  StepBy(fill, 127u);

  EXPECT_FALSE(fill.IsDone());
}

TEST_F(RandomFillTest, IsDoneOnceDarkAgain) {
  RandomFill fill;
  StepBy(fill, 128u);
  Frame frame;

  fill.Draw(frame);

  EXPECT_TRUE(fill.IsDone());
  EXPECT_EQ(CountLit(frame), 0u);
}

TEST_F(RandomFillTest, StaysAtItsEnd) {
  RandomFill fill;
  StepBy(fill, 140u);
  Frame frame;

  fill.Draw(frame);

  EXPECT_TRUE(fill.IsDone());
  EXPECT_EQ(CountLit(frame), 0u);
}

TEST_F(RandomFillTest, StepsEach30Milliseconds) {
  static_assert(RandomFill::GetMillisecondsPerStep() == 30u, "30 ms");
  EXPECT_EQ(RandomFill::GetMillisecondsPerStep(), 30u);
}

// Done, it draws the dark cube by darkening it, not by darkening each voxel.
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
