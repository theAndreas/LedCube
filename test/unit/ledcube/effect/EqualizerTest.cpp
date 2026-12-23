// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/effect/Equalizer.h"

#include <gtest/gtest.h>
#include <stdint.h>

#include "ledcube/Frame.h"
#include "ledcube/animation/Animation.h"
#include "test/support/fixtures/unit/ledcube/effect/EqualizerFixture.h"

namespace ledcube {
namespace {

/*!
 * Test that it has, where the compiler checks it, the members a Player calls,
 * of the types Animation.h names.
 */
TEST_F(EqualizerTest, MeetsTheContractOfAnAnimation) {
  static_assert(internal::IsAnimation<Equalizer>::kValue,
                "Equalizer is an animation a Player can play");
}

/*!
 * Test that before the first step every bar is at height 0 and darkens its
 * columns of a frame lit in full.
 */
TEST_F(EqualizerTest, StartsWithEveryBarDown) {
  Equalizer const equalizer;
  Frame frame;
  frame.SetVoxels();

  equalizer.Draw(frame);

  EXPECT_EQ(frame.GetVoxelsZ(0, 0), 0x00u);
  EXPECT_EQ(frame.GetVoxelsZ(7, 7), 0x00u);
}

/*!
 * Test that with seed 1, at the first step, the bars at (0, 0) and (6, 0) rise
 * to the heights they draw, 2 and 7.
 */
TEST_F(EqualizerTest, RaisesABarToTheHeightItDraws) {
  Equalizer equalizer;
  StepBy(equalizer, 1u);
  Frame frame;

  equalizer.Draw(frame);

  EXPECT_EQ(frame.GetVoxelsZ(0, 0), 0x03u);
  EXPECT_EQ(frame.GetVoxelsZ(6, 0), 0x7Fu);
}

/*!
 * Test that the other three columns of the bar at (6, 0), 7 high at the first
 * step of seed 1, are lit as high.
 */
TEST_F(EqualizerTest, LightsTheFourColumnsOfABar) {
  Equalizer equalizer;
  StepBy(equalizer, 1u);
  Frame frame;

  equalizer.Draw(frame);

  EXPECT_EQ(frame.GetVoxelsZ(7, 1), 0x7Fu);
  EXPECT_EQ(frame.GetVoxelsZ(6, 1), 0x7Fu);
  EXPECT_EQ(frame.GetVoxelsZ(7, 0), 0x7Fu);
}

/*!
 * Test that the bar at (0, 2), which draws a height of 0 at the first step of
 * seed 1, stays down.
 */
TEST_F(EqualizerTest, KeepsABarDownThatDrawsNothing) {
  Equalizer equalizer;
  StepBy(equalizer, 1u);
  Frame frame;

  equalizer.Draw(frame);

  EXPECT_EQ(frame.GetVoxelsZ(0, 2), 0x00u);
}

/*!
 * Test that the bar at (0, 0), which draws less than its 2 at the second step
 * of seed 1, falls back to 1.
 */
TEST_F(EqualizerTest, LetsABarThatDrawsLessSpringBack) {
  Equalizer equalizer;
  StepBy(equalizer, 2u);
  Frame frame;

  equalizer.Draw(frame);

  EXPECT_EQ(frame.GetVoxelsZ(0, 0), 0x01u);
}

/*!
 * Test that the bar at (4, 0), at 2, which draws 2, no higher, at the third
 * step of seed 1, falls back to 1.
 */
TEST_F(EqualizerTest, LetsABarThatDrawsNoHigherSpringBack) {
  Equalizer equalizer;
  StepBy(equalizer, 3u);
  Frame frame;

  equalizer.Draw(frame);

  EXPECT_EQ(frame.GetVoxelsZ(4, 0), 0x01u);
}

/*!
 * Test that the bar at (6, 4), which draws the greatest height, 8, at the first
 * step of seed 1, rises to the top.
 */
TEST_F(EqualizerTest, RaisesABarToTheTop) {
  Equalizer equalizer;
  StepBy(equalizer, 1u);
  Frame frame;

  equalizer.Draw(frame);

  EXPECT_EQ(frame.GetVoxelsZ(6, 4), 0xFFu);
}

/*!
 * Test that the bars play on and on, never done: their end is the Playlist's
 * seconds.
 */
TEST(EqualizerNeverDoneTest, IsNeverDone) {
  static_assert(!Equalizer::IsDone(), "the bars play on and on");
  EXPECT_FALSE(Equalizer::IsDone());
}

/*!
 * Test that a step takes 80 ms where it is made with no time of its own.
 */
TEST(EqualizerNeverDoneTest, StepsEach80Milliseconds) {
  Equalizer const effect{};

  EXPECT_EQ(effect.GetMillisecondsPerStep(), 80u);
}

/*!
 * Test that a step takes the time it is made with.
 */
TEST(EqualizerNeverDoneTest, StepsEachTimeItIsMadeWith) {
  Equalizer const effect{25u};

  EXPECT_EQ(effect.GetMillisecondsPerStep(), 25u);
}

}  // namespace
}  // namespace ledcube
