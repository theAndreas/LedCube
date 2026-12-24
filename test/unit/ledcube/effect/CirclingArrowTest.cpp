// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/effect/CirclingArrow.h"

#include <gtest/gtest.h>

#include "ledcube/Frame.h"
#include "ledcube/animation/Animation.h"
#include "test/support/frames.h"
#include "test/support/stepping.h"

namespace ledcube {
namespace {

/*!
 * Test that CirclingArrow has the members a Player calls, of the types
 * Animation.h names, as the compiler checks.
 */
TEST(CirclingArrowTest, MeetsTheContractOfAnAnimation) {
  static_assert(internal::IsAnimation<CirclingArrow>::kValue,
                "CirclingArrow is an animation a Player can play");
}

/*!
 * Test that it starts on the front face, its point at the left, y 0, and its
 * shaft at the right.
 */
TEST(CirclingArrowTest, StartsOnTheFrontFacePointingLeft) {
  CirclingArrow const effect;
  Frame frame;

  effect.Draw(frame);

  EXPECT_EQ(frame.GetVoxelsZ(0u, 7u), 0x18u);
  EXPECT_EQ(frame.GetVoxelsZ(0u, 3u), 0xFFu);
  EXPECT_EQ(frame.GetVoxelsZ(0u, 0u), 0x18u);
  EXPECT_EQ(CountLit(frame), 28u);
}

/*!
 * Test that after 7 steps it points along the left face, and after 28 is back
 * on the front.
 */
TEST(CirclingArrowTest, RunsRoundTheCornerAndBack) {
  CirclingArrow effect;
  Frame start;
  Frame left;
  Frame back;

  effect.Draw(start);
  StepBy(effect, 7u);
  effect.Draw(left);
  StepBy(effect, 21u);
  effect.Draw(back);

  EXPECT_EQ(left.GetVoxelsX(0u, 3u), 0xFFu);
  EXPECT_EQ(left.GetVoxelsZ(4u, 0u), 0xFFu);
  EXPECT_EQ(CountDiffering(start, back), 0u);
}

/*!
 * Test that it, which runs on and on, is never done: its end is the Playlist's
 * seconds.
 */
TEST(CirclingArrowTest, IsNeverDone) {
  static_assert(!CirclingArrow::IsDone(), "it runs on");
  EXPECT_FALSE(CirclingArrow::IsDone());
}

/*!
 * Test that 5 steps in it draws the same on a frame with every voxel lit as on
 * a dark one.
 */
TEST(CirclingArrowTest, DarkensTheFrameFirst) {
  CirclingArrow effect;
  StepBy(effect, 5u);
  Frame dark;
  Frame lit;
  lit.SetVoxels();

  effect.Draw(dark);
  effect.Draw(lit);

  EXPECT_EQ(CountDiffering(dark, lit), 0u);
}

/*!
 * Test that a step takes 60 ms where it is made with no time of its own.
 */
TEST(CirclingArrowTest, StepsEach60Milliseconds) {
  CirclingArrow const effect;

  EXPECT_EQ(effect.GetMillisecondsPerStep(), 60u);
}

/*!
 * Test that a step takes the time it is made with.
 */
TEST(CirclingArrowTest, StepsEachTimeItIsMadeWith) {
  CirclingArrow const effect{25u};

  EXPECT_EQ(effect.GetMillisecondsPerStep(), 25u);
}

}  // namespace
}  // namespace ledcube
