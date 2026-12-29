// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/effect/Umbrella.h"

#include <gtest/gtest.h>
#include <stdint.h>

#include "ledcube/Frame.h"
#include "ledcube/animation/Animation.h"
#include "test/support/fixtures/unit/ledcube/effect/UmbrellaFixture.h"
#include "test/support/frames.h"
#include "test/support/stepping.h"

namespace ledcube {
namespace {

/*!
 * Test that Umbrella has the members a Player calls, of the types Animation.h
 * names, as the compiler checks.
 */
TEST_F(UmbrellaTest, MeetsTheContractOfAnAnimation) {
  static_assert(internal::IsAnimation<Umbrella>::value,
                "Umbrella is an animation a Player can play");
}

/*!
 * Test that it is closed for the first 24 steps: all its voxels lie within 2 of
 * the axis.
 */
TEST_F(UmbrellaTest, IsClosedAtTheStart) {
  Umbrella effect;

  for (uint8_t step{0u}; step <= 24u; step++) {
    Frame frame;
    effect.Draw(frame);
    EXPECT_LE(ReachOf(frame), 2u) << "step " << int{step};
    effect.Step();
  }
}

/*!
 * Test that it opens wider and wider from step 24 to 64, stays open until step
 * 192, as wide as the cube at some step, and closes until step 232.
 */
TEST_F(UmbrellaTest, OpensAndCloses) {
  EXPECT_LE(ReachOf(SeenAfter<Umbrella>(24u)), 2u);
  EXPECT_EQ(ReachOf(SeenAfter<Umbrella>(44u)), 3u);
  EXPECT_EQ(ReachOf(SeenAfter<Umbrella>(64u)), 4u);
  EXPECT_EQ(ReachOf(SeenAfter<Umbrella>(192u)), 4u);
  EXPECT_EQ(ReachOf(SeenAfter<Umbrella>(212u)), 3u);
  EXPECT_LE(ReachOf(SeenAfter<Umbrella>(232u)), 2u);
}

/*!
 * Test that while it is open, its roof lies in the 2 layers at the top, its
 * ribs running out from the tip of the stick, over the stick and its crook
 * alone.
 */
TEST_F(UmbrellaTest, HasAStickUnderItsRoof) {
  Umbrella effect;
  StepBy(effect, 64u);

  for (uint8_t step{64u}; step <= 192u; step++) {
    Frame frame;
    effect.Draw(frame);
    EXPECT_EQ(CountLitInLayer(frame, 0u), 1u) << "step " << int{step};
    EXPECT_EQ(CountLitInLayer(frame, 1u), 2u) << "step " << int{step};
    for (uint8_t z{2u}; z < 6u; z++) {
      EXPECT_EQ(CountLitInLayer(frame, z), 1u) << "step " << int{step};
    }
    EXPECT_GE(CountLitInLayer(frame, 6u), 8u) << "step " << int{step};
    EXPECT_GE(CountLitInLayer(frame, 7u), 12u) << "step " << int{step};
    effect.Step();
  }
}

/*!
 * Test that it turns: open, it shows another picture 8 steps on, and the same
 * one 32 steps on, as a rib is where the next one was.
 */
TEST_F(UmbrellaTest, TurnsItsRibs) {
  Frame const open{SeenAfter<Umbrella>(70u)};

  EXPECT_NE(CountDiffering(open, SeenAfter<Umbrella>(78u)), 0u);
  EXPECT_EQ(CountDiffering(open, SeenAfter<Umbrella>(102u)), 0u);
}

/*!
 * Test that it is not done after 1000 steps: it runs on and on.
 */
TEST_F(UmbrellaTest, IsNeverDone) {
  Umbrella effect;

  StepBy(effect, 1000u);

  EXPECT_FALSE(effect.IsDone());
}

/*!
 * Test that 60 steps in it draws the same on a frame with every voxel lit as on
 * a dark one.
 */
TEST_F(UmbrellaTest, DarkensWhatTheFrameHeld) {
  Umbrella effect;
  StepBy(effect, 60u);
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
TEST_F(UmbrellaTest, StepsEach40Milliseconds) {
  Umbrella const effect;

  EXPECT_EQ(effect.GetMillisecondsPerStep(), 40u);
}

/*!
 * Test that a step takes the time it is made with.
 */
TEST_F(UmbrellaTest, StepsEachTimeItIsMadeWith) {
  Umbrella const effect{25u};

  EXPECT_EQ(effect.GetMillisecondsPerStep(), 25u);
}

}  // namespace
}  // namespace ledcube
