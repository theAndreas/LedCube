// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/effect/Plasma.h"

#include <gtest/gtest.h>
#include <stdint.h>

#include "ledcube/Frame.h"
#include "ledcube/animation/Animation.h"
#include "test/support/frames.h"
#include "test/support/stepping.h"

namespace ledcube {
namespace {

/*!
 * Test that Plasma has the members a Player calls, of the types Animation.h
 * names, as the compiler checks.
 */
TEST(PlasmaTest, MeetsTheContractOfAnAnimation) {
  static_assert(internal::IsAnimation<Plasma>::value,
                "Plasma is an animation a Player can play");
}

/*!
 * Test that it lights the voxels near where its four waves cancel, reckoned by
 * hand for a few rows of the first frame.
 */
TEST(PlasmaTest, LightsTheVoxelsNearTheSurface) {
  Plasma const effect;
  Frame frame;

  effect.Draw(frame);

  EXPECT_EQ(frame.GetVoxelsX(0u, 0u), 0x01u);
  EXPECT_EQ(frame.GetVoxelsX(5u, 0u), 0x80u);
  EXPECT_EQ(frame.GetVoxelsX(6u, 6u), 0x7Fu);
  EXPECT_EQ(frame.GetVoxelsX(7u, 6u), 0x3Eu);
}

/*!
 * Test that the surface is seen all the time and never fills the cube: 52 to
 * 186 voxels in each step of a round.
 */
TEST(PlasmaTest, ShowsASurfaceInEachStep) {
  Plasma effect;

  for (uint16_t step{0u}; step < 256u; step++) {
    Frame frame;
    effect.Draw(frame);
    EXPECT_GE(CountLit(frame), 52u) << "step " << step;
    EXPECT_LE(CountLit(frame), 186u) << "step " << step;
    effect.Step();
  }
}

/*!
 * Test that it moves in each step, and shows the first frame again after a
 * round of 256.
 */
TEST(PlasmaTest, MovesOnThroughARoundOf256Steps) {
  Plasma effect;
  Frame first;
  effect.Draw(first);
  Frame before{first};

  for (uint16_t step{0u}; step < 256u; step++) {
    effect.Step();
    Frame frame;
    effect.Draw(frame);
    EXPECT_GE(CountDiffering(before, frame), 3u) << "step " << step;
    before = frame;
  }

  EXPECT_EQ(CountDiffering(first, before), 0u);
}

/*!
 * Test that it is not done after 1000 steps: it runs on and on.
 */
TEST(PlasmaTest, IsNeverDone) {
  Plasma effect;

  StepBy(effect, 1000u);

  EXPECT_FALSE(effect.IsDone());
}

/*!
 * Test that 5 steps in it draws the same on a frame with every voxel lit as on
 * a dark one.
 */
TEST(PlasmaTest, DarkensWhatTheFrameHeld) {
  Plasma effect;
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
TEST(PlasmaTest, StepsEach40Milliseconds) {
  Plasma const effect;

  EXPECT_EQ(effect.GetMillisecondsPerStep(), 40u);
}

/*!
 * Test that a step takes the time it is made with.
 */
TEST(PlasmaTest, StepsEachTimeItIsMadeWith) {
  Plasma const effect{25u};

  EXPECT_EQ(effect.GetMillisecondsPerStep(), 25u);
}

}  // namespace
}  // namespace ledcube
