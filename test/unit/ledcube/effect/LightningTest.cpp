// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/effect/Lightning.h"

#include <gtest/gtest.h>
#include <stdint.h>

#include "ledcube/Frame.h"
#include "ledcube/animation/Animation.h"
#include "ledcube/effect/random.h"

namespace ledcube {
namespace {

static_assert(internal::IsAnimation<Lightning>::kValue,
              "Lightning is an animation a Player can play");

void StepBy(Lightning& lightning, uint8_t steps) {
  for (uint8_t i{0u}; i < steps; i++) {
    lightning.Step();
  }
}

// Each test seeds the effects with 1: the bolt runs from (3, 4, 7) through
// (5, 3, 5), (4, 2, 3) and (4, 1, 1) to (2, 2, 0).
class LightningTest : public ::testing::Test {
 protected:
  void SetUp() override { SeedEffects(1u); }
};

TEST_F(LightningTest, IsDarkBeforeItStrikes) {
  Lightning const lightning;
  Frame frame;
  frame.SetVoxels();

  lightning.Draw(frame);

  EXPECT_EQ(frame.GetVoxelFast(3, 4, 7), 0u);
  EXPECT_EQ(frame.GetVoxelFast(0, 0, 0), 0u);
}

TEST_F(LightningTest, StrikesFromTheTopToTheBottomAtTheFirstStep) {
  Lightning lightning;
  StepBy(lightning, 1u);
  Frame frame;

  lightning.Draw(frame);

  EXPECT_EQ(frame.GetVoxelFast(3, 4, 7), 1u);
  EXPECT_EQ(frame.GetVoxelFast(5, 3, 5), 1u);
  EXPECT_EQ(frame.GetVoxelFast(4, 2, 3), 1u);
  EXPECT_EQ(frame.GetVoxelFast(4, 1, 1), 1u);
  EXPECT_EQ(frame.GetVoxelFast(2, 2, 0), 1u);
}

TEST_F(LightningTest, DrawsALineBetweenTwoPoints) {
  Lightning lightning;
  StepBy(lightning, 1u);
  Frame frame;

  lightning.Draw(frame);

  // Between (3, 4, 7) and (5, 3, 5), by Bresenham's steps.
  EXPECT_EQ(frame.GetVoxelFast(4, 3, 6), 1u);
}

TEST_F(LightningTest, StrikesANewBoltAtTheNextRun) {
  Lightning first;
  StepBy(first, 1u);
  Lightning second;
  StepBy(second, 1u);
  Frame frame;

  second.Draw(frame);

  // The next numbers of the same generator: from (4, 2, 7) through (5, 4, 5),
  // (5, 4, 3) and (4, 3, 1) to (4, 3, 0).
  EXPECT_EQ(frame.GetVoxelFast(4, 2, 7), 1u);
  EXPECT_EQ(frame.GetVoxelFast(4, 3, 0), 1u);
  EXPECT_EQ(frame.GetVoxelFast(3, 4, 7), 0u);
}

TEST_F(LightningTest, KeepsABoltThatTurnsBelowZeroAtZero) {
  // Seed 9 turns x from 0 to -1 at layer 3: the bolt runs from (2, 2, 7)
  // through (0, 2, 5), (0, 1, 3) and (2, 2, 1) to (4, 2, 0).
  SeedEffects(9u);
  Lightning lightning;
  StepBy(lightning, 1u);
  Frame frame;

  lightning.Draw(frame);

  EXPECT_EQ(frame.GetVoxelFast(0, 1, 3), 1u);
  EXPECT_EQ(frame.GetVoxelFast(4, 2, 0), 1u);
}

TEST_F(LightningTest, KeepsABoltThatTurnsAboveSevenAtSeven) {
  // Seed 4 turns x from 7 to 9 at layer 0: the bolt runs from (2, 4, 7)
  // through (4, 5, 5), (5, 5, 3) and (7, 3, 1) to (7, 4, 0).
  SeedEffects(4u);
  Lightning lightning;
  StepBy(lightning, 1u);
  Frame frame;

  lightning.Draw(frame);

  EXPECT_EQ(frame.GetVoxelFast(7, 3, 1), 1u);
  EXPECT_EQ(frame.GetVoxelFast(7, 4, 0), 1u);
}

TEST_F(LightningTest, LightsTheBoltForTwoSteps) {
  Lightning lightning;
  StepBy(lightning, 2u);
  Frame frame;

  lightning.Draw(frame);

  EXPECT_EQ(frame.GetVoxelFast(2, 2, 0), 1u);
}

TEST_F(LightningTest, FlickersOutAtTheThirdStep) {
  Lightning lightning;
  StepBy(lightning, 3u);
  Frame frame;

  lightning.Draw(frame);

  EXPECT_EQ(frame.GetVoxelFast(3, 4, 7), 0u);
  EXPECT_EQ(frame.GetVoxelFast(2, 2, 0), 0u);
}

TEST_F(LightningTest, StrikesTheSameBoltAgainAtTheFourthStep) {
  Lightning lightning;
  StepBy(lightning, 4u);
  Frame frame;

  lightning.Draw(frame);

  EXPECT_EQ(frame.GetVoxelFast(3, 4, 7), 1u);
  EXPECT_EQ(frame.GetVoxelFast(2, 2, 0), 1u);
}

TEST_F(LightningTest, GoesOutAfterIt) {
  Lightning lightning;
  StepBy(lightning, 5u);
  Frame frame;

  lightning.Draw(frame);

  EXPECT_EQ(frame.GetVoxelFast(2, 2, 0), 0u);
}

TEST_F(LightningTest, IsNotDoneDuringTheDarkAfter) {
  Lightning lightning;

  StepBy(lightning, 9u);

  EXPECT_FALSE(lightning.IsDone());
}

TEST_F(LightningTest, IsDoneAfterTenSteps) {
  Lightning lightning;

  StepBy(lightning, 10u);

  EXPECT_TRUE(lightning.IsDone());
}

TEST_F(LightningTest, StaysDarkAtItsEnd) {
  Lightning lightning;
  StepBy(lightning, 20u);
  Frame frame;

  lightning.Draw(frame);

  EXPECT_TRUE(lightning.IsDone());
  EXPECT_EQ(frame.GetVoxelFast(2, 2, 0), 0u);
}

TEST_F(LightningTest, StepsEach50Milliseconds) {
  static_assert(Lightning::GetMillisecondsPerStep() == 50u, "50 ms");
  EXPECT_EQ(Lightning::GetMillisecondsPerStep(), 50u);
}

}  // namespace
}  // namespace ledcube
