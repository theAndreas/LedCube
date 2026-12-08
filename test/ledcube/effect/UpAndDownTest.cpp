// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/effect/UpAndDown.h"

#include <gtest/gtest.h>
#include <stdint.h>

#include "ledcube/Frame.h"
#include "ledcube/animation/Animation.h"
#include "ledcube/effect/random.h"

namespace ledcube {
namespace {

static_assert(internal::IsAnimation<UpAndDown>::kValue,
              "UpAndDown is an animation a Player can play");

void StepBy(UpAndDown& effect, uint8_t steps) {
  for (uint8_t i{0u}; i < steps; i++) {
    effect.Step();
  }
}

// The voxels lit in the top layer.
uint8_t CountedAtTheTop(Frame const& frame) {
  uint8_t count{0u};
  for (uint8_t y{0u}; y < kLedsPerSide; y++) {
    for (uint8_t x{0u}; x < kLedsPerSide; x++) {
      count = static_cast<uint8_t>(count + frame.GetVoxelFast(x, y, 7u));
    }
  }
  return count;
}

// Each test seeds the effects with 1: the columns drop in an order that
// starts with (7, 0) and (5, 5) and ends with (4, 4), and rise in one that
// starts with (0, 3) and ends with (5, 3).
class UpAndDownTest : public ::testing::Test {
 protected:
  void SetUp() override { SeedEffects(1u); }
};

TEST_F(UpAndDownTest, StartsWithTheTopLayerLit) {
  UpAndDown const effect;
  Frame frame;

  effect.Draw(frame);

  EXPECT_EQ(frame.GetVoxelsZFast(7, 0), 0x80u);
  EXPECT_EQ(frame.GetVoxelsZFast(4, 4), 0x80u);
}

TEST_F(UpAndDownTest, DarkensWhatItFindsFirst) {
  UpAndDown const effect;
  Frame frame;
  frame.SetVoxels();

  effect.Draw(frame);

  EXPECT_EQ(frame.GetVoxelsZFast(3, 3), 0x80u);
}

TEST_F(UpAndDownTest, HoldsAllAtTheTopFor11Steps) {
  UpAndDown effect;
  StepBy(effect, 11u);
  Frame frame;

  effect.Draw(frame);

  EXPECT_EQ(frame.GetVoxelsZFast(7, 0), 0x80u);
}

TEST_F(UpAndDownTest, DropsTheFirstColumnAtStep12) {
  UpAndDown effect;
  StepBy(effect, 12u);
  Frame frame;

  effect.Draw(frame);

  EXPECT_EQ(frame.GetVoxelsZFast(7, 0), 0x40u);
  EXPECT_EQ(frame.GetVoxelsZFast(5, 5), 0x80u);
}

TEST_F(UpAndDownTest, DropsTheNextColumnAStepLater) {
  UpAndDown effect;
  StepBy(effect, 13u);
  Frame frame;

  effect.Draw(frame);

  EXPECT_EQ(frame.GetVoxelsZFast(7, 0), 0x20u);
  EXPECT_EQ(frame.GetVoxelsZFast(5, 5), 0x40u);
}

TEST_F(UpAndDownTest, HoldsAVoxelAtTheBottom) {
  UpAndDown effect;
  StepBy(effect, 20u);
  Frame frame;

  effect.Draw(frame);

  EXPECT_EQ(frame.GetVoxelsZFast(7, 0), 0x01u);
}

TEST_F(UpAndDownTest, HasTheLastColumnStillFallingAtStep80) {
  UpAndDown effect;
  StepBy(effect, 80u);
  Frame frame;

  effect.Draw(frame);

  EXPECT_EQ(frame.GetVoxelsZFast(4, 4), 0x02u);
}

TEST_F(UpAndDownTest, LetsTheLastColumnLandAtStep81) {
  UpAndDown effect;
  StepBy(effect, 81u);
  Frame frame;

  effect.Draw(frame);

  EXPECT_EQ(frame.GetVoxelsZFast(4, 4), 0x01u);
}

TEST_F(UpAndDownTest, HoldsAllAtTheBottomUntilStep92) {
  UpAndDown effect;
  StepBy(effect, 92u);
  Frame frame;

  effect.Draw(frame);

  EXPECT_EQ(frame.GetVoxelsZFast(0, 3), 0x01u);
  EXPECT_EQ(frame.GetVoxelsZFast(7, 0), 0x01u);
}

TEST_F(UpAndDownTest, RaisesTheColumnsInAnotherOrderFromStep93) {
  UpAndDown effect;
  StepBy(effect, 93u);
  Frame frame;

  effect.Draw(frame);

  EXPECT_EQ(frame.GetVoxelsZFast(0, 3), 0x02u);
  EXPECT_EQ(frame.GetVoxelsZFast(7, 0), 0x01u);
}

TEST_F(UpAndDownTest, HasTheLastColumnStillRisingAtStep161) {
  UpAndDown effect;
  StepBy(effect, 161u);
  Frame frame;

  effect.Draw(frame);

  EXPECT_EQ(frame.GetVoxelsZFast(5, 3), 0x40u);
}

TEST_F(UpAndDownTest, HasAllAtTheTopAgainAtStep162) {
  UpAndDown effect;
  StepBy(effect, 162u);
  Frame frame;

  effect.Draw(frame);

  EXPECT_FALSE(effect.IsDone());
  EXPECT_EQ(frame.GetVoxelsZFast(5, 3), 0x80u);
  EXPECT_EQ(frame.GetVoxelsZFast(0, 3), 0x80u);
}

TEST_F(UpAndDownTest, IsNotDoneWhileItHoldsAtTheTop) {
  UpAndDown effect;

  StepBy(effect, 172u);

  EXPECT_FALSE(effect.IsDone());
}

TEST_F(UpAndDownTest, IsDoneAfter173Steps) {
  UpAndDown effect;

  StepBy(effect, 173u);

  EXPECT_TRUE(effect.IsDone());
}

TEST_F(UpAndDownTest, StaysAtTheTopOnceDone) {
  UpAndDown effect;
  StepBy(effect, 220u);
  Frame frame;

  effect.Draw(frame);

  EXPECT_TRUE(effect.IsDone());
  EXPECT_EQ(frame.GetVoxelsZFast(5, 3), 0x80u);
}

TEST_F(UpAndDownTest, DropsInANewOrderAtTheNextRun) {
  UpAndDown first;
  StepBy(first, 1u);
  UpAndDown second;
  StepBy(second, 12u);
  Frame frame;

  second.Draw(frame);

  // The next number of the same generator drops (5, 4) first, (7, 0) later.
  EXPECT_EQ(frame.GetVoxelsZFast(5, 4), 0x40u);
  EXPECT_EQ(frame.GetVoxelsZFast(7, 0), 0x80u);
}

// After the hold and n steps, n columns have started, one a step.
class UpAndDownOneByOneTest : public ::testing::TestWithParam<uint8_t> {
 protected:
  void SetUp() override { SeedEffects(1u); }
};

TEST_P(UpAndDownOneByOneTest, StartsAColumnAStep) {
  uint8_t const started{GetParam()};
  UpAndDown effect;
  StepBy(effect, static_cast<uint8_t>(11u + started));
  Frame frame;

  effect.Draw(frame);

  EXPECT_EQ(CountedAtTheTop(frame), 64u - started);
}

INSTANTIATE_TEST_SUITE_P(Started, UpAndDownOneByOneTest,
                         ::testing::Values(1u, 17u, 40u, 64u));

TEST(UpAndDownTimeTest, StepsEach50Milliseconds) {
  static_assert(UpAndDown::GetMillisecondsPerStep() == 50u, "50 ms");
  EXPECT_EQ(UpAndDown::GetMillisecondsPerStep(), 50u);
}

}  // namespace
}  // namespace ledcube
