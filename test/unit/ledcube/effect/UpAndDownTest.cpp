// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/effect/UpAndDown.h"

#include <gtest/gtest.h>
#include <stdint.h>

#include "ledcube/Frame.h"
#include "ledcube/animation/Animation.h"
#include "test/support/fixtures/unit/ledcube/effect/UpAndDownFixture.h"

namespace ledcube {
namespace {

/*!
 * Test that UpAndDown has the members a Player calls, of the types
 * Animation.h names, as the compiler checks.
 */
TEST_F(UpAndDownTest, MeetsTheContractOfAnAnimation) {
  static_assert(internal::IsAnimation<UpAndDown>::kValue,
                "UpAndDown is an animation a Player can play");
}

/*!
 * Test that before a step every column is lit in the top layer alone.
 */
TEST_F(UpAndDownTest, StartsWithTheTopLayerLit) {
  UpAndDown const effect;
  Frame frame;

  effect.Draw(frame);

  EXPECT_EQ(frame.GetVoxelsZ(7, 0), 0x80u);
  EXPECT_EQ(frame.GetVoxelsZ(4, 4), 0x80u);
}

/*!
 * Test that of a frame lit in full only the top layer stays lit.
 */
TEST_F(UpAndDownTest, DarkensWhatItFindsFirst) {
  UpAndDown const effect;
  Frame frame;
  frame.SetVoxels();

  effect.Draw(frame);

  EXPECT_EQ(frame.GetVoxelsZ(3, 3), 0x80u);
}

/*!
 * Test that at step 11, the last of the hold at the top, the columns are
 * still there.
 */
TEST_F(UpAndDownTest, HoldsAllAtTheTopFor11Steps) {
  UpAndDown effect;
  StepBy(effect, 11u);
  Frame frame;

  effect.Draw(frame);

  EXPECT_EQ(frame.GetVoxelsZ(7, 0), 0x80u);
}

/*!
 * Test that at step 12 of seed 1 the first column of its order, (7, 0), is a
 * layer down, the second, (5, 5), still at the top.
 */
TEST_F(UpAndDownTest, DropsTheFirstColumnAtStep12) {
  UpAndDown effect;
  StepBy(effect, 12u);
  Frame frame;

  effect.Draw(frame);

  EXPECT_EQ(frame.GetVoxelsZ(7, 0), 0x40u);
  EXPECT_EQ(frame.GetVoxelsZ(5, 5), 0x80u);
}

/*!
 * Test that at step 13 of seed 1 (7, 0) is two layers down and (5, 5), the
 * second, one.
 */
TEST_F(UpAndDownTest, DropsTheNextColumnAStepLater) {
  UpAndDown effect;
  StepBy(effect, 13u);
  Frame frame;

  effect.Draw(frame);

  EXPECT_EQ(frame.GetVoxelsZ(7, 0), 0x20u);
  EXPECT_EQ(frame.GetVoxelsZ(5, 5), 0x40u);
}

/*!
 * Test that at step 20 of seed 1 (7, 0), at the bottom since step 18, stays
 * there.
 */
TEST_F(UpAndDownTest, HoldsAVoxelAtTheBottom) {
  UpAndDown effect;
  StepBy(effect, 20u);
  Frame frame;

  effect.Draw(frame);

  EXPECT_EQ(frame.GetVoxelsZ(7, 0), 0x01u);
}

/*!
 * Test that at step 80 of seed 1 (4, 4), the last column to drop, is a layer
 * above the bottom.
 */
TEST_F(UpAndDownTest, HasTheLastColumnStillFallingAtStep80) {
  UpAndDown effect;
  StepBy(effect, 80u);
  Frame frame;

  effect.Draw(frame);

  EXPECT_EQ(frame.GetVoxelsZ(4, 4), 0x02u);
}

/*!
 * Test that at step 81 of seed 1 (4, 4), the last column, reaches the
 * bottom.
 */
TEST_F(UpAndDownTest, LetsTheLastColumnLandAtStep81) {
  UpAndDown effect;
  StepBy(effect, 81u);
  Frame frame;

  effect.Draw(frame);

  EXPECT_EQ(frame.GetVoxelsZ(4, 4), 0x01u);
}

/*!
 * Test that at step 92 of seed 1, the last of the hold at the bottom,
 * (0, 3), the first to rise, is still there.
 */
TEST_F(UpAndDownTest, HoldsAllAtTheBottomUntilStep92) {
  UpAndDown effect;
  StepBy(effect, 92u);
  Frame frame;

  effect.Draw(frame);

  EXPECT_EQ(frame.GetVoxelsZ(0, 3), 0x01u);
  EXPECT_EQ(frame.GetVoxelsZ(7, 0), 0x01u);
}

/*!
 * Test that at step 93 of seed 1 (0, 3), first in the order of the rise, is
 * a layer up, and (7, 0), first in the drop's, still at the bottom.
 */
TEST_F(UpAndDownTest, RaisesTheColumnsInAnotherOrderFromStep93) {
  UpAndDown effect;
  StepBy(effect, 93u);
  Frame frame;

  effect.Draw(frame);

  EXPECT_EQ(frame.GetVoxelsZ(0, 3), 0x02u);
  EXPECT_EQ(frame.GetVoxelsZ(7, 0), 0x01u);
}

/*!
 * Test that at step 161 of seed 1 (5, 3), the last to rise, is a layer below
 * the top.
 */
TEST_F(UpAndDownTest, HasTheLastColumnStillRisingAtStep161) {
  UpAndDown effect;
  StepBy(effect, 161u);
  Frame frame;

  effect.Draw(frame);

  EXPECT_EQ(frame.GetVoxelsZ(5, 3), 0x40u);
}

/*!
 * Test that at step 162 of seed 1, at which (5, 3) reaches the top, all are
 * at the top, yet it is not done, as a hold follows.
 */
TEST_F(UpAndDownTest, HasAllAtTheTopAgainAtStep162) {
  UpAndDown effect;
  StepBy(effect, 162u);
  Frame frame;

  effect.Draw(frame);

  EXPECT_FALSE(effect.IsDone());
  EXPECT_EQ(frame.GetVoxelsZ(5, 3), 0x80u);
  EXPECT_EQ(frame.GetVoxelsZ(0, 3), 0x80u);
}

/*!
 * Test that it is not done at step 172, the last of the hold at the top.
 */
TEST_F(UpAndDownTest, IsNotDoneWhileItHoldsAtTheTop) {
  UpAndDown effect;

  StepBy(effect, 172u);

  EXPECT_FALSE(effect.IsDone());
}

/*!
 * Test that it is done at step 173, the end of the hold.
 */
TEST_F(UpAndDownTest, IsDoneAfter173Steps) {
  UpAndDown effect;

  StepBy(effect, 173u);

  EXPECT_TRUE(effect.IsDone());
}

/*!
 * Test that steps past its end leave every column at the top.
 */
TEST_F(UpAndDownTest, StaysAtTheTopOnceDone) {
  UpAndDown effect;
  StepBy(effect, 220u);
  Frame frame;

  effect.Draw(frame);

  EXPECT_TRUE(effect.IsDone());
  EXPECT_EQ(frame.GetVoxelsZ(5, 3), 0x80u);
}

/*!
 * Test that a second UpAndDown after a first has drawn its orders takes the
 * next number of the generator, another order.
 *
 * - A first UpAndDown draws the orders of seed 1.
 * - A second drops (5, 4) first, and (7, 0), the first's first, later.
 */
TEST_F(UpAndDownTest, DropsInANewOrderAtTheNextRun) {
  UpAndDown first;
  StepBy(first, 1u);
  UpAndDown second;
  StepBy(second, 12u);
  Frame frame;

  second.Draw(frame);

  // The next number of the same generator drops (5, 4) first, (7, 0) later.
  EXPECT_EQ(frame.GetVoxelsZ(5, 4), 0x40u);
  EXPECT_EQ(frame.GetVoxelsZ(7, 0), 0x80u);
}

/*!
 * Test that 1, 17, 40 and 64 steps after the hold of seed 1 as many columns
 * have left the top, the 64th the last.
 */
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

/*!
 * Test that a step takes 50 ms where it is made with no time of its own.
 */
TEST(UpAndDownTimeTest, StepsEach50Milliseconds) {
  UpAndDown const effect{};

  EXPECT_EQ(effect.GetMillisecondsPerStep(), 50u);
}

/*!
 * Test that a step takes the time it is made with.
 */
TEST(UpAndDownTimeTest, StepsEachTimeItIsMadeWith) {
  UpAndDown const effect{25u};

  EXPECT_EQ(effect.GetMillisecondsPerStep(), 25u);
}

}  // namespace
}  // namespace ledcube
