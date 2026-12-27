// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/effect/Starfield.h"

#include <gtest/gtest.h>
#include <stdint.h>

#include "ledcube/Frame.h"
#include "ledcube/animation/Animation.h"
#include "test/support/fixtures/unit/ledcube/effect/StarfieldFixture.h"
#include "test/support/frames.h"
#include "test/support/stepping.h"

namespace ledcube {
namespace {

/*!
 * Test that Starfield has the members a Player calls, of the types Animation.h
 * names, as the compiler checks.
 */
TEST_F(StarfieldTest, MeetsTheContractOfAnAnimation) {
  static_assert(internal::IsAnimation<Starfield>::value,
                "Starfield is an animation a Player can play");
}

/*!
 * Test that no star is seen before the first step, which puts them behind the
 * back.
 */
TEST_F(StarfieldTest, ShowsNoStarAtFirst) {
  Starfield const effect;
  Frame frame;
  frame.SetVoxels();

  effect.Draw(frame);

  EXPECT_EQ(CountLit(frame), 0u);
}

/*!
 * Test that the first star of seed 1, which flies to y 1 and z 7 on the front
 * face, comes in at the back, at x 7, nearer the middle: at y 3 and z 5, as 3
 * voxels before the front and 7 behind it leave 3 / 10 of its way aside.
 */
TEST_F(StarfieldTest, LetsAStarComeOutOfTheMiddleOfTheBack) {
  Starfield effect;
  Frame frame;

  StepBy(effect, 1u);
  effect.Draw(frame);

  EXPECT_EQ(CountLit(frame), 1u);
  EXPECT_EQ(frame.GetVoxel(7u, 3u, 5u), 1u);
}

/*!
 * Test that the same star flies outward on its way to the front: at x 3, half
 * its way aside, it is at y 2 and z 5, and at x 0 at y 1 and z 7.
 */
TEST_F(StarfieldTest, LetsAStarFlyOutwardToTheFront) {
  Starfield effect;
  Frame halfway;
  Frame front;

  StepBy(effect, 5u);
  effect.Draw(halfway);
  StepBy(effect, 3u);
  effect.Draw(front);

  EXPECT_EQ(halfway.GetVoxel(3u, 2u, 5u), 1u);
  EXPECT_EQ(front.GetVoxel(0u, 1u, 7u), 1u);
}

/*!
 * Test that a step after it reached the front the star is gone, to come in
 * again elsewhere.
 */
TEST_F(StarfieldTest, TakesAStarAwayAfterTheFront) {
  Starfield effect;
  Frame frame;

  StepBy(effect, 9u);
  effect.Draw(frame);

  EXPECT_EQ(frame.GetVoxel(0u, 1u, 7u), 0u);
}

/*!
 * Test that 5 steps in it draws the same on a frame with every voxel lit as on
 * a dark one.
 */
TEST_F(StarfieldTest, DarkensWhatTheFrameHeld) {
  Starfield effect;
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
 * Test that it, which runs on and on, is never done: its end is the Playlist's
 * seconds.
 */
TEST_F(StarfieldTest, IsNeverDone) {
  static_assert(!Starfield::IsDone(), "it runs on");
  EXPECT_FALSE(Starfield::IsDone());
}

/*!
 * Test that a step takes 60 ms where it is made with no time of its own.
 */
TEST_F(StarfieldTest, StepsEach60Milliseconds) {
  Starfield const effect;

  EXPECT_EQ(effect.GetMillisecondsPerStep(), 60u);
}

/*!
 * Test that a step takes the time it is made with.
 */
TEST_F(StarfieldTest, StepsEachTimeItIsMadeWith) {
  Starfield const effect{25u};

  EXPECT_EQ(effect.GetMillisecondsPerStep(), 25u);
}

}  // namespace
}  // namespace ledcube
