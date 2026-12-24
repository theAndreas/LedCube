// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/effect/SpinningFrame.h"

#include <gtest/gtest.h>

#include "ledcube/Frame.h"
#include "ledcube/animation/Animation.h"
#include "test/support/frames.h"
#include "test/support/stepping.h"

namespace ledcube {
namespace {

/*!
 * Test that SpinningFrame has the members a Player calls, of the types
 * Animation.h names, as the compiler checks.
 */
TEST(SpinningFrameTest, MeetsTheContractOfAnAnimation) {
  static_assert(internal::IsAnimation<SpinningFrame>::kValue,
                "SpinningFrame is an animation a Player can play");
}

/*!
 * Test that at the start the frame is the rows at y 4 of the bottom and the top
 * layer, and the voxels at x 0 and 7 between.
 */
TEST(SpinningFrameTest, LightsTheOutlineAlone) {
  SpinningFrame const effect;
  Frame frame;

  effect.Draw(frame);

  EXPECT_EQ(frame.GetVoxelsX(4u, 0u), 0xFFu);
  EXPECT_EQ(frame.GetVoxelsX(4u, 3u), 0x81u);
  EXPECT_EQ(frame.GetVoxelsX(4u, 7u), 0xFFu);
  EXPECT_EQ(CountLit(frame), 28u);
}

/*!
 * Test that 16 steps turn it a quarter, to the plane at x 4.
 */
TEST(SpinningFrameTest, TurnsAQuarterIn16Steps) {
  SpinningFrame effect;
  StepBy(effect, 16u);
  Frame frame;

  effect.Draw(frame);

  EXPECT_EQ(frame.GetVoxelsY(4u, 0u), 0xFFu);
  EXPECT_EQ(frame.GetVoxelsY(4u, 3u), 0x81u);
  EXPECT_EQ(CountLit(frame), 28u);
}

/*!
 * Test that it, which runs on and on, is never done: its end is the Playlist's
 * seconds.
 */
TEST(SpinningFrameTest, IsNeverDone) {
  static_assert(!SpinningFrame::IsDone(), "it runs on");
  EXPECT_FALSE(SpinningFrame::IsDone());
}

/*!
 * Test that 5 steps in it draws the same on a frame with every voxel lit as on
 * a dark one.
 */
TEST(SpinningFrameTest, DarkensTheFrameFirst) {
  SpinningFrame effect;
  StepBy(effect, 5u);
  Frame dark;
  Frame lit;
  lit.SetVoxels();

  effect.Draw(dark);
  effect.Draw(lit);

  EXPECT_EQ(CountDiffering(dark, lit), 0u);
}

/*!
 * Test that a step takes 30 ms where it is made with no time of its own.
 */
TEST(SpinningFrameTest, StepsEach30Milliseconds) {
  SpinningFrame const effect;

  EXPECT_EQ(effect.GetMillisecondsPerStep(), 30u);
}

/*!
 * Test that a step takes the time it is made with.
 */
TEST(SpinningFrameTest, StepsEachTimeItIsMadeWith) {
  SpinningFrame const effect{25u};

  EXPECT_EQ(effect.GetMillisecondsPerStep(), 25u);
}

}  // namespace
}  // namespace ledcube
