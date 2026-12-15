// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/effect/UpAndDown.h"

#include <gtest/gtest.h>
#include <stdint.h>

#include "ledcube/Frame.h"
#include "ledcube/animation/Animation.h"
#include "ledcube/effect/random.h"
#include "test/support/fixtures/unit/ledcube/effect/UpAndDownFixture.h"

namespace ledcube {
namespace {

// Tests, where the compiler checks it, that it has the members a Player calls,
// of the types Animation.h names.
TEST_F(UpAndDownTest, MeetsTheContractOfAnAnimation) {
  static_assert(internal::IsAnimation<UpAndDown>::kValue,
                "UpAndDown is an animation a Player can play");
}

// Tests every column before a step, each lit in the top layer alone.
TEST_F(UpAndDownTest, StartsWithTheTopLayerLit) {
  UpAndDown const effect;
  Frame frame;

  effect.Draw(frame);

  EXPECT_EQ(frame.GetVoxelsZFast(7, 0), 0x80u);
  EXPECT_EQ(frame.GetVoxelsZFast(4, 4), 0x80u);
}

// Tests a frame lit in full, of which only the top layer stays lit.
TEST_F(UpAndDownTest, DarkensWhatItFindsFirst) {
  UpAndDown const effect;
  Frame frame;
  frame.SetVoxels();

  effect.Draw(frame);

  EXPECT_EQ(frame.GetVoxelsZFast(3, 3), 0x80u);
}

// Tests step 11, the last of the hold at the top.
TEST_F(UpAndDownTest, HoldsAllAtTheTopFor11Steps) {
  UpAndDown effect;
  StepBy(effect, 11u);
  Frame frame;

  effect.Draw(frame);

  EXPECT_EQ(frame.GetVoxelsZFast(7, 0), 0x80u);
}

// Tests step 12 of seed 1: the first column of its order, (7, 0), a layer down,
// the second, (5, 5), still at the top.
TEST_F(UpAndDownTest, DropsTheFirstColumnAtStep12) {
  UpAndDown effect;
  StepBy(effect, 12u);
  Frame frame;

  effect.Draw(frame);

  EXPECT_EQ(frame.GetVoxelsZFast(7, 0), 0x40u);
  EXPECT_EQ(frame.GetVoxelsZFast(5, 5), 0x80u);
}

// Tests step 13 of seed 1: (7, 0) two layers down, (5, 5), the second, one.
TEST_F(UpAndDownTest, DropsTheNextColumnAStepLater) {
  UpAndDown effect;
  StepBy(effect, 13u);
  Frame frame;

  effect.Draw(frame);

  EXPECT_EQ(frame.GetVoxelsZFast(7, 0), 0x20u);
  EXPECT_EQ(frame.GetVoxelsZFast(5, 5), 0x40u);
}

// Tests step 20 of seed 1: (7, 0), at the bottom since step 18, stays there.
TEST_F(UpAndDownTest, HoldsAVoxelAtTheBottom) {
  UpAndDown effect;
  StepBy(effect, 20u);
  Frame frame;

  effect.Draw(frame);

  EXPECT_EQ(frame.GetVoxelsZFast(7, 0), 0x01u);
}

// Tests step 80 of seed 1: (4, 4), the last column to drop, a layer above the
// bottom.
TEST_F(UpAndDownTest, HasTheLastColumnStillFallingAtStep80) {
  UpAndDown effect;
  StepBy(effect, 80u);
  Frame frame;

  effect.Draw(frame);

  EXPECT_EQ(frame.GetVoxelsZFast(4, 4), 0x02u);
}

// Tests step 81 of seed 1, at which (4, 4), the last column, reaches the
// bottom.
TEST_F(UpAndDownTest, LetsTheLastColumnLandAtStep81) {
  UpAndDown effect;
  StepBy(effect, 81u);
  Frame frame;

  effect.Draw(frame);

  EXPECT_EQ(frame.GetVoxelsZFast(4, 4), 0x01u);
}

// Tests step 92 of seed 1, the last of the hold at the bottom: (0, 3), the
// first to rise, still there.
TEST_F(UpAndDownTest, HoldsAllAtTheBottomUntilStep92) {
  UpAndDown effect;
  StepBy(effect, 92u);
  Frame frame;

  effect.Draw(frame);

  EXPECT_EQ(frame.GetVoxelsZFast(0, 3), 0x01u);
  EXPECT_EQ(frame.GetVoxelsZFast(7, 0), 0x01u);
}

// Tests step 93 of seed 1: (0, 3), first in the order of the rise, a layer up,
// (7, 0), first in the drop's, still at the bottom.
TEST_F(UpAndDownTest, RaisesTheColumnsInAnotherOrderFromStep93) {
  UpAndDown effect;
  StepBy(effect, 93u);
  Frame frame;

  effect.Draw(frame);

  EXPECT_EQ(frame.GetVoxelsZFast(0, 3), 0x02u);
  EXPECT_EQ(frame.GetVoxelsZFast(7, 0), 0x01u);
}

// Tests step 161 of seed 1: (5, 3), the last to rise, a layer below the top.
TEST_F(UpAndDownTest, HasTheLastColumnStillRisingAtStep161) {
  UpAndDown effect;
  StepBy(effect, 161u);
  Frame frame;

  effect.Draw(frame);

  EXPECT_EQ(frame.GetVoxelsZFast(5, 3), 0x40u);
}

// Tests step 162 of seed 1, at which (5, 3) reaches the top: all at the top,
// yet not done, as a hold follows.
TEST_F(UpAndDownTest, HasAllAtTheTopAgainAtStep162) {
  UpAndDown effect;
  StepBy(effect, 162u);
  Frame frame;

  effect.Draw(frame);

  EXPECT_FALSE(effect.IsDone());
  EXPECT_EQ(frame.GetVoxelsZFast(5, 3), 0x80u);
  EXPECT_EQ(frame.GetVoxelsZFast(0, 3), 0x80u);
}

// Tests step 172, the last of the hold at the top.
TEST_F(UpAndDownTest, IsNotDoneWhileItHoldsAtTheTop) {
  UpAndDown effect;

  StepBy(effect, 172u);

  EXPECT_FALSE(effect.IsDone());
}

// Tests step 173, the end of the hold.
TEST_F(UpAndDownTest, IsDoneAfter173Steps) {
  UpAndDown effect;

  StepBy(effect, 173u);

  EXPECT_TRUE(effect.IsDone());
}

// Tests steps past its end, which leave every column at the top.
TEST_F(UpAndDownTest, StaysAtTheTopOnceDone) {
  UpAndDown effect;
  StepBy(effect, 220u);
  Frame frame;

  effect.Draw(frame);

  EXPECT_TRUE(effect.IsDone());
  EXPECT_EQ(frame.GetVoxelsZFast(5, 3), 0x80u);
}

// Tests a second UpAndDown after a first has drawn its orders: it takes the
// next number of the generator, another order.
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

// Tests 1, 17, 40 and 64 steps after the hold of seed 1: as many columns have
// left the top, the 64th the last.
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

// Tests the time of a step, also where the compiler computes it.
TEST(UpAndDownTimeTest, StepsEach50Milliseconds) {
  static_assert(UpAndDown::GetMillisecondsPerStep() == 50u, "50 ms");
  EXPECT_EQ(UpAndDown::GetMillisecondsPerStep(), 50u);
}

}  // namespace
}  // namespace ledcube
