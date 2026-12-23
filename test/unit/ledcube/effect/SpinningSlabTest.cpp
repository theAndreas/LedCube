// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/effect/SpinningSlab.h"

#include <gtest/gtest.h>
#include <stdint.h>

#include "ledcube/Frame.h"
#include "ledcube/animation/Animation.h"
#include "test/support/fixtures/unit/ledcube/effect/SpinningSlabFixture.h"

namespace ledcube {
namespace {

/*!
 * Test that SpinningSlab has the members a Player calls, of the types
 * Animation.h names, as the compiler checks.
 */
TEST(SpinningSlabTest, MeetsTheContractOfAnAnimation) {
  static_assert(internal::IsAnimation<SpinningSlab>::kValue,
                "SpinningSlab is an animation a Player can play");
}

/*!
 * Test that at angle 0, before a step, the slab is the rows at y 3 and 4,
 * from x 0 to x 7, the two beside the axis, and no other, in every layer.
 */
TEST(SpinningSlabTest, StartsAsTheRowsAtYThreeAndFour) {
  SpinningSlab const slab;
  Frame frame;

  slab.Draw(frame);

  EXPECT_EQ(ReadLayer(frame, 0u),
            (LayerRows{{0u, 0u, 0u, 0xFFu, 0xFFu, 0u, 0u, 0u}}));
  EXPECT_TRUE(IsTheSameInEveryLayer(frame));
}

/*!
 * Test that drawing on a frame lit in full darkens all of it but the slab.
 */
TEST(SpinningSlabTest, DarkensWhatItFindsFirst) {
  SpinningSlab const slab;
  Frame frame;
  frame.SetVoxels();

  slab.Draw(frame);

  EXPECT_EQ(ReadLayer(frame, 7u),
            (LayerRows{{0u, 0u, 0u, 0xFFu, 0xFFu, 0u, 0u, 0u}}));
  EXPECT_TRUE(IsTheSameInEveryLayer(frame));
}

/*!
 * Test that 8 steps, an eighth of a turn, give the diagonal from (0, 0) to
 * (7, 7) and those beside it, a voxel along x off it on either side, as
 * they lie 0.7 voxels from it, within the slab.
 */
TEST(SpinningSlabTest, TurnsAnEighthIn8Steps) {
  SpinningSlab slab;
  StepBy(slab, 8u);
  Frame frame;

  slab.Draw(frame);

  EXPECT_EQ(
      ReadLayer(frame, 3u),
      (LayerRows{{0x03u, 0x07u, 0x0Eu, 0x1Cu, 0x38u, 0x70u, 0xE0u, 0xC0u}}));
  EXPECT_TRUE(IsTheSameInEveryLayer(frame));
}

/*!
 * Test that 16 steps, a quarter turn, give the columns at x 3 and 4, from y
 * 0 to y 7.
 */
TEST(SpinningSlabTest, TurnsAQuarterIn16Steps) {
  SpinningSlab slab;
  StepBy(slab, 16u);
  Frame frame;

  slab.Draw(frame);

  EXPECT_EQ(
      ReadLayer(frame, 5u),
      (LayerRows{{0x18u, 0x18u, 0x18u, 0x18u, 0x18u, 0x18u, 0x18u, 0x18u}}));
  EXPECT_TRUE(IsTheSameInEveryLayer(frame));
}

/*!
 * Test that at each step of a turn the slab lies symmetric about the axis,
 * the same in every layer, and lights 16 to 22 voxels of a layer, about 2
 * voxels thick, more where it runs across into the corners.
 */
TEST(SpinningSlabTest, LiesSymmetricAboutTheAxisAtEachStep) {
  SpinningSlab slab;
  Frame frame;

  for (uint8_t step{0u}; step < kStepsPerTurn; step++) {
    slab.Draw(frame);

    EXPECT_TRUE(IsSymmetricAboutTheAxis(frame)) << "step " << +step;
    EXPECT_TRUE(IsTheSameInEveryLayer(frame)) << "step " << +step;
    EXPECT_GE(CountLitInALayer(frame), 16u) << "step " << +step;
    EXPECT_LE(CountLitInALayer(frame), 22u) << "step " << +step;
    slab.Step();
  }
}

/*!
 * Test that 32 steps, a half turn, bring it back to the rows at y 3 and 4,
 * as it is symmetric about the axis.
 */
TEST(SpinningSlabTest, LiesAsAtTheStartAfterAHalfTurn) {
  SpinningSlab slab;
  StepBy(slab, kStepsPerTurn / 2u);
  Frame frame;

  slab.Draw(frame);

  EXPECT_EQ(ReadLayer(frame, 0u),
            (LayerRows{{0u, 0u, 0u, 0xFFu, 0xFFu, 0u, 0u, 0u}}));
}

/*!
 * Test that a spinning slab, which runs on and on, is never done: its end is
 * the Playlist's seconds.
 */
TEST(SpinningSlabTest, IsNeverDone) {
  static_assert(!SpinningSlab::IsDone(), "a spinning slab runs on");
  EXPECT_FALSE(SpinningSlab::IsDone());
}

/*!
 * Test that a step takes 30 ms where it is made with no time of its own.
 */
TEST(SpinningSlabTest, StepsEach30Milliseconds) {
  SpinningSlab const effect{};

  EXPECT_EQ(effect.GetMillisecondsPerStep(), 30u);
}

/*!
 * Test that a step takes the time it is made with.
 */
TEST(SpinningSlabTest, StepsEachTimeItIsMadeWith) {
  SpinningSlab const effect{25u};

  EXPECT_EQ(effect.GetMillisecondsPerStep(), 25u);
}

}  // namespace
}  // namespace ledcube
