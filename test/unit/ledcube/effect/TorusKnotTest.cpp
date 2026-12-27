// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/effect/TorusKnot.h"

#include <gtest/gtest.h>
#include <stdint.h>

#include "ledcube/Frame.h"
#include "ledcube/animation/Animation.h"
#include "test/support/frames.h"
#include "test/support/stepping.h"

namespace ledcube {
namespace {

/*!
 * Test that TorusKnot has the members a Player calls, of the types Animation.h
 * names, as the compiler checks.
 */
TEST(TorusKnotTest, MeetsTheContractOfAnAnimation) {
  static_assert(internal::IsAnimation<TorusKnot>::value,
                "TorusKnot is an animation a Player can play");
}

/*!
 * Test that the point starts at the outer edge of the torus, half way up, with
 * its trail behind it: 48 points on 30 voxels, over the whole height.
 */
TEST(TorusKnotTest, DrawsThePointAndItsTrail) {
  TorusKnot const effect;
  Frame frame;

  effect.Draw(frame);

  EXPECT_EQ(frame.GetVoxel(7u, 4u, 4u), 1u);
  EXPECT_EQ(CountLit(frame), 30u);
  EXPECT_EQ(LitLayers(frame), 0xFFu);
}

/*!
 * Test that the trail winds about the central axis and leaves it dark: no step
 * of a round lights one of the four columns in the middle.
 */
TEST(TorusKnotTest, LeavesTheHoleOfTheTorusDark) {
  TorusKnot effect;
  Frame seen;

  for (uint16_t step{0u}; step < 256u; step++) {
    Frame frame;
    effect.Draw(frame);
    AddLit(seen, frame);
    effect.Step();
  }

  EXPECT_EQ(seen.GetVoxelsZ(3u, 3u), 0u);
  EXPECT_EQ(seen.GetVoxelsZ(4u, 3u), 0u);
  EXPECT_EQ(seen.GetVoxelsZ(3u, 4u), 0u);
  EXPECT_EQ(seen.GetVoxelsZ(4u, 4u), 0u);
}

/*!
 * Test that the knot turns as the point runs: once through the knot, after 128
 * steps, the point is on the other side of the cube, and after 256 it is back.
 */
TEST(TorusKnotTest, TurnsHalfATurnWhileThePointRunsThroughTheKnot) {
  TorusKnot effect;
  Frame first;
  Frame turned;
  Frame round;

  effect.Draw(first);
  StepBy(effect, 128u);
  effect.Draw(turned);
  StepBy(effect, 128u);
  effect.Draw(round);

  EXPECT_EQ(turned.GetVoxel(0u, 4u, 4u), 1u);
  EXPECT_NE(CountDiffering(first, turned), 0u);
  EXPECT_EQ(CountDiffering(first, round), 0u);
}

/*!
 * Test that it is not done after 1000 steps: it runs on and on.
 */
TEST(TorusKnotTest, IsNeverDone) {
  TorusKnot effect;

  StepBy(effect, 1000u);

  EXPECT_FALSE(effect.IsDone());
}

/*!
 * Test that 5 steps in it draws the same on a frame with every voxel lit as on
 * a dark one.
 */
TEST(TorusKnotTest, DarkensWhatTheFrameHeld) {
  TorusKnot effect;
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
TEST(TorusKnotTest, StepsEach40Milliseconds) {
  TorusKnot const effect;

  EXPECT_EQ(effect.GetMillisecondsPerStep(), 40u);
}

/*!
 * Test that a step takes the time it is made with.
 */
TEST(TorusKnotTest, StepsEachTimeItIsMadeWith) {
  TorusKnot const effect{25u};

  EXPECT_EQ(effect.GetMillisecondsPerStep(), 25u);
}

}  // namespace
}  // namespace ledcube
