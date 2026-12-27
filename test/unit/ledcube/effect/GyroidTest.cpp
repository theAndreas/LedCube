// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/effect/Gyroid.h"

#include <gtest/gtest.h>
#include <stdint.h>

#include "ledcube/Frame.h"
#include "ledcube/animation/Animation.h"
#include "test/support/frames.h"
#include "test/support/stepping.h"

namespace ledcube {
namespace {

/*!
 * Test that Gyroid has the members a Player calls, of the types Animation.h
 * names, as the compiler checks.
 */
TEST(GyroidTest, MeetsTheContractOfAnAnimation) {
  static_assert(internal::IsAnimation<Gyroid>::value,
                "Gyroid is an animation a Player can play");
}

/*!
 * Test that it lights the voxels near the gyroid, reckoned by hand
 * for a few rows of the first frame.
 */
TEST(GyroidTest, LightsTheVoxelsNearTheSurface) {
  Gyroid const effect;
  Frame frame;

  effect.Draw(frame);

  EXPECT_EQ(frame.GetVoxelsX(0u, 0u), 0x21u);
  EXPECT_EQ(frame.GetVoxelsX(1u, 0u), 0xC0u);
  EXPECT_EQ(frame.GetVoxelsX(2u, 0u), 0x00u);
  EXPECT_EQ(frame.GetVoxelsX(4u, 0u), 0x1Cu);
}

/*!
 * Test that the surface is seen all the time and never fills the cube: 71 to
 * 94 voxels in each step of a round.
 */
TEST(GyroidTest, ShowsASurfaceInEachStep) {
  Gyroid effect;

  for (uint16_t step{0u}; step < 256u; step++) {
    Frame frame;
    effect.Draw(frame);
    EXPECT_GE(CountLit(frame), 71u) << "step " << step;
    EXPECT_LE(CountLit(frame), 94u) << "step " << step;
    effect.Step();
  }
}

/*!
 * Test that it moves in each step, and shows the first frame again after a
 * round of 256.
 */
TEST(GyroidTest, MovesOnThroughARoundOf256Steps) {
  Gyroid effect;
  Frame first;
  effect.Draw(first);
  Frame before{first};

  for (uint16_t step{0u}; step < 256u; step++) {
    effect.Step();
    Frame frame;
    effect.Draw(frame);
    EXPECT_GE(CountDiffering(before, frame), 12u) << "step " << step;
    before = frame;
  }

  EXPECT_EQ(CountDiffering(first, before), 0u);
}

/*!
 * Test that it is not done after 1000 steps: it runs on and on.
 */
TEST(GyroidTest, IsNeverDone) {
  Gyroid effect;

  StepBy(effect, 1000u);

  EXPECT_FALSE(effect.IsDone());
}

/*!
 * Test that 5 steps in it draws the same on a frame with every voxel lit as on
 * a dark one.
 */
TEST(GyroidTest, DarkensWhatTheFrameHeld) {
  Gyroid effect;
  StepBy(effect, 5u);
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
TEST(GyroidTest, StepsEach40Milliseconds) {
  Gyroid const effect;

  EXPECT_EQ(effect.GetMillisecondsPerStep(), 40u);
}

/*!
 * Test that a step takes the time it is made with.
 */
TEST(GyroidTest, StepsEachTimeItIsMadeWith) {
  Gyroid const effect{25u};

  EXPECT_EQ(effect.GetMillisecondsPerStep(), 25u);
}

}  // namespace
}  // namespace ledcube
