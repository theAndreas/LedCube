// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/effect/SpinningTop.h"

#include <gtest/gtest.h>
#include <stdint.h>

#include "ledcube/Frame.h"
#include "ledcube/animation/Animation.h"
#include "test/support/fixtures/unit/ledcube/effect/SpinningTopFixture.h"
#include "test/support/frames.h"
#include "test/support/stepping.h"

namespace ledcube {
namespace {

/*!
 * Test that SpinningTop has the members a Player calls, of the types
 * Animation.h names, as the compiler checks.
 */
TEST_F(SpinningTopTest, MeetsTheContractOfAnAnimation) {
  static_assert(internal::IsAnimation<SpinningTop>::value,
                "SpinningTop is an animation a Player can play");
}

/*!
 * Test that it stands upright on its tip at first: the column of its stem is
 * lit from the ground to layer 6, and its rim lies in layer 3 alone, the
 * widest of the layers.
 */
TEST_F(SpinningTopTest, StandsUprightAtFirst) {
  Frame const frame{SeenAfter<SpinningTop>(0u)};

  EXPECT_EQ(frame.GetVoxelsZ(4u, 4u), 0x7Fu);
  EXPECT_EQ(CountLitInLayer(frame, 0u), 1u);
  EXPECT_GT(CountLitInLayer(frame, 3u), 8u);
  EXPECT_EQ(CountLitInLayer(frame, 6u), 1u);
}

/*!
 * Test that it spins: its rim, which has gaps, lies otherwise a step later,
 * while the stem stands still.
 */
TEST_F(SpinningTopTest, Spins) {
  Frame const before{SeenAfter<SpinningTop>(10u)};
  Frame const after{SeenAfter<SpinningTop>(11u)};

  EXPECT_NE(CountDiffering(before, after), 0u);
  EXPECT_EQ(before.GetVoxelsZ(4u, 4u), after.GetVoxelsZ(4u, 4u));
}

/*!
 * Test that it spins slower once it begins to wobble: over 8 steps from step 75
 * on, in which it does not lean yet, less of its rim changes than over 8 steps
 * before.
 */
TEST_F(SpinningTopTest, SpinsSlowerAsItWobbles) {
  EXPECT_LT(CountChanging(75u, 8u), CountChanging(60u, 8u));
}

/*!
 * Test that it still stands upright after 75 steps, and wobbles 100 steps
 * later: the upper end of its stem has left the axis.
 */
TEST_F(SpinningTopTest, BeginsToWobble) {
  EXPECT_EQ(SeenAfter<SpinningTop>(75u).GetVoxel(4u, 4u, 6u), 1u);
  EXPECT_EQ(SeenAfter<SpinningTop>(175u).GetVoxel(4u, 4u, 6u), 0u);
}

/*!
 * Test that it falls over and lies still from step 215 to step 240, lower than
 * it stood: on its tip and its rim, so in the bottom layer in more than one
 * voxel, and with the layers from 6 on dark.
 */
TEST_F(SpinningTopTest, FallsOverAndLiesStill) {
  Frame const fallen{SeenAfter<SpinningTop>(215u)};
  Frame const later{SeenAfter<SpinningTop>(239u)};

  EXPECT_EQ(CountDiffering(fallen, later), 0u);
  EXPECT_GT(CountLitInLayer(fallen, 0u), 1u);
  EXPECT_EQ(CountLitInLayer(fallen, 6u), 0u);
  EXPECT_EQ(CountLitInLayer(fallen, 7u), 0u);
}

/*!
 * Test that it falls and is set upright step by step, not at once: its highest
 * voxel is in layer 6 before it falls, in layer 5 on the way down, in layer 4
 * as it lies, and in layer 5 again on the way up.
 */
TEST_F(SpinningTopTest, FallsAndRisesStepByStep) {
  EXPECT_EQ(CountLitInLayer(SeenAfter<SpinningTop>(199u), 6u), 1u);
  EXPECT_EQ(CountLitInLayer(SeenAfter<SpinningTop>(210u), 6u), 0u);
  EXPECT_NE(CountLitInLayer(SeenAfter<SpinningTop>(210u), 5u), 0u);
  EXPECT_EQ(CountLitInLayer(SeenAfter<SpinningTop>(239u), 5u), 0u);
  EXPECT_NE(CountLitInLayer(SeenAfter<SpinningTop>(239u), 4u), 0u);
  EXPECT_NE(CountLitInLayer(SeenAfter<SpinningTop>(242u), 5u), 0u);
}

/*!
 * Test that no part of it is below the ground or beyond a face, where it would
 * be drawn elsewhere or not at all: the voxels lit at each step of four rounds,
 * in which it leans to other sides, are 23 to 45, as many as it has.
 */
TEST_F(SpinningTopTest, StaysWithinTheCube) {
  SpinningTop effect;

  for (uint16_t step{0u}; step < 1000u; step++) {
    Frame frame;
    effect.Draw(frame);
    EXPECT_GE(CountLit(frame), 23u) << "step " << step;
    EXPECT_LE(CountLit(frame), 45u) << "step " << step;
    effect.Step();
  }
}

/*!
 * Test that it is spun again: after a round of 250 steps it stands upright as
 * at the start.
 */
TEST_F(SpinningTopTest, IsSpunAgain) {
  Frame const frame{SeenAfter<SpinningTop>(250u)};

  EXPECT_EQ(frame.GetVoxelsZ(4u, 4u), 0x7Fu);
  EXPECT_EQ(CountLitInLayer(frame, 0u), 1u);
}

/*!
 * Test that it leans to all sides as it wobbles: over the wobble, steps 75 to
 * 200, the upper end of its stem, all that layer 6 shows, is seen left and
 * right, before and behind the axis.
 */
TEST_F(SpinningTopTest, LeansToAllSides) {
  SpinningTop effect;
  StepBy(effect, 75u);
  Frame seen;

  for (uint8_t step{75u}; step < 200u; step++) {
    Frame frame;
    effect.Draw(frame);
    AddLit(seen, frame);
    effect.Step();
  }

  EXPECT_NE(seen.GetVoxelsY(3u, 6u), 0u);
  EXPECT_NE(seen.GetVoxelsY(5u, 6u), 0u);
  EXPECT_NE(seen.GetVoxelsX(3u, 6u), 0u);
  EXPECT_NE(seen.GetVoxelsX(5u, 6u), 0u);
}

/*!
 * Test that it is not done after 1000 steps: it runs on and on.
 */
TEST_F(SpinningTopTest, IsNeverDone) {
  SpinningTop effect;

  StepBy(effect, 1000u);

  EXPECT_FALSE(effect.IsDone());
}

/*!
 * Test that 180 steps in it draws the same on a frame with every voxel lit as
 * on a dark one.
 */
TEST_F(SpinningTopTest, DarkensWhatTheFrameHeld) {
  SpinningTop effect;
  StepBy(effect, 180u);
  Frame dark;
  Frame lit;
  lit.SetVoxels();

  effect.Draw(dark);
  effect.Draw(lit);

  EXPECT_NE(CountLit(dark), 0u);
  EXPECT_EQ(CountDiffering(dark, lit), 0u);
}

/*!
 * Test that a step takes 40 ms where it is made with no time of its own.
 */
TEST_F(SpinningTopTest, StepsEach40Milliseconds) {
  SpinningTop const effect;

  EXPECT_EQ(effect.GetMillisecondsPerStep(), 40u);
}

/*!
 * Test that a step takes the time it is made with.
 */
TEST_F(SpinningTopTest, StepsEachTimeItIsMadeWith) {
  SpinningTop const effect{25u};

  EXPECT_EQ(effect.GetMillisecondsPerStep(), 25u);
}

}  // namespace
}  // namespace ledcube
