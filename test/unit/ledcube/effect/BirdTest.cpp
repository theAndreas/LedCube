// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/effect/Bird.h"

#include <gtest/gtest.h>
#include <stdint.h>

#include "ledcube/Frame.h"
#include "ledcube/animation/Animation.h"
#include "test/support/frames.h"
#include "test/support/stepping.h"

namespace ledcube {
namespace {

/*!
 * Test that Bird has the members a Player calls, of the types Animation.h
 * names, as the compiler checks.
 */
TEST(BirdTest, MeetsTheContractOfAnAnimation) {
  static_assert(internal::IsAnimation<Bird>::value,
                "Bird is an animation a Player can play");
}

/*!
 * Test that it starts with its wings level, all of it in layer 4.
 */
TEST(BirdTest, StartsWithItsWingsLevel) {
  Bird const effect;
  Frame frame;

  effect.Draw(frame);

  EXPECT_EQ(LitLayers(frame), 0x10u);
}

/*!
 * Test that a quarter of a beat later, 4 steps, its wings are up to layer 7
 * and its body sinks to layer 3, and half a beat after that its wings are down
 * to layer 1 and its body has risen to layer 5.
 */
TEST(BirdTest, BeatsItsWings) {
  Bird effect;
  Frame up;
  Frame down;

  StepBy(effect, 4u);
  effect.Draw(up);
  StepBy(effect, 8u);
  effect.Draw(down);

  EXPECT_EQ(LitLayers(up), 0xF8u);
  EXPECT_EQ(LitLayers(down), 0x3Eu);
}

/*!
 * Test that it circles: at first its right wing reaches to the wall at x 7, and
 * half a circle later, 43 steps, to the one at x 0.
 */
TEST(BirdTest, Circles) {
  Bird effect;
  Frame first;
  Frame opposite;

  effect.Draw(first);
  StepBy(effect, 43u);
  effect.Draw(opposite);

  EXPECT_NE(CountLitAtX(first, 7u), 0u);
  EXPECT_EQ(CountLitAtX(first, 0u), 0u);
  EXPECT_EQ(CountLitAtX(opposite, 7u), 0u);
  EXPECT_NE(CountLitAtX(opposite, 0u), 0u);
}

/*!
 * Test that it shows the same after 256 steps, when the circles and the beats
 * come round together.
 */
TEST(BirdTest, ComesRoundAfter256Steps) {
  Bird effect;
  Frame first;
  Frame later;

  effect.Draw(first);
  StepBy(effect, 256u);
  effect.Draw(later);

  EXPECT_EQ(CountDiffering(first, later), 0u);
}

/*!
 * Test that 5 steps in it draws the same on a frame with every voxel lit as on
 * a dark one.
 */
TEST(BirdTest, DarkensWhatTheFrameHeld) {
  Bird effect;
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
TEST(BirdTest, IsNeverDone) {
  static_assert(!Bird::IsDone(), "it runs on");
  EXPECT_FALSE(Bird::IsDone());
}

/*!
 * Test that a step takes 40 ms where it is made with no time of its own.
 */
TEST(BirdTest, StepsEach40Milliseconds) {
  Bird const effect;

  EXPECT_EQ(effect.GetMillisecondsPerStep(), 40u);
}

/*!
 * Test that a step takes the time it is made with.
 */
TEST(BirdTest, StepsEachTimeItIsMadeWith) {
  Bird const effect{25u};

  EXPECT_EQ(effect.GetMillisecondsPerStep(), 25u);
}

}  // namespace
}  // namespace ledcube
