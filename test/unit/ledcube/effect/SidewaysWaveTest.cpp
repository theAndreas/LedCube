// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/effect/SidewaysWave.h"

#include <gtest/gtest.h>

#include "ledcube/Frame.h"
#include "ledcube/animation/Animation.h"
#include "test/support/frames.h"
#include "test/support/stepping.h"

namespace ledcube {
namespace {

/*!
 * Test that SidewaysWave has the members a Player calls, of the types
 * Animation.h names, as the compiler checks.
 */
TEST(SidewaysWaveTest, MeetsTheContractOfAnAnimation) {
  static_assert(internal::IsAnimation<SidewaysWave>::kValue,
                "SidewaysWave is an animation a Player can play");
}

/*!
 * Test that at the start the column at x 0 stands at y 4 and that at x 4, a
 * quarter of a wave on, at y 7, each lit from the bottom to the top.
 */
TEST(SidewaysWaveTest, StandsUprightAtTheSine) {
  SidewaysWave const effect;
  Frame frame;

  effect.Draw(frame);

  EXPECT_EQ(frame.GetVoxelsZ(0u, 4u), 0xFFu);
  EXPECT_EQ(frame.GetVoxelsZ(4u, 7u), 0xFFu);
  EXPECT_EQ(CountLit(frame), 64u);
}

/*!
 * Test that after 4 steps, a column's part of the wave, x 3 stands where x 4
 * did.
 */
TEST(SidewaysWaveTest, MovesTheWaveOn) {
  SidewaysWave effect;
  StepBy(effect, 4u);
  Frame frame;

  effect.Draw(frame);

  EXPECT_EQ(frame.GetVoxelsZ(3u, 7u), 0xFFu);
}

/*!
 * Test that it, which runs on and on, is never done: its end is the Playlist's
 * seconds.
 */
TEST(SidewaysWaveTest, IsNeverDone) {
  static_assert(!SidewaysWave::IsDone(), "it runs on");
  EXPECT_FALSE(SidewaysWave::IsDone());
}

/*!
 * Test that 5 steps in it draws the same on a frame with every voxel lit as on
 * a dark one.
 */
TEST(SidewaysWaveTest, DarkensTheFrameFirst) {
  SidewaysWave effect;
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
TEST(SidewaysWaveTest, StepsEach30Milliseconds) {
  SidewaysWave const effect;

  EXPECT_EQ(effect.GetMillisecondsPerStep(), 30u);
}

/*!
 * Test that a step takes the time it is made with.
 */
TEST(SidewaysWaveTest, StepsEachTimeItIsMadeWith) {
  SidewaysWave const effect{25u};

  EXPECT_EQ(effect.GetMillisecondsPerStep(), 25u);
}

}  // namespace
}  // namespace ledcube
