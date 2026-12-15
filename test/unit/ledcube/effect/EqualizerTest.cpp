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

// Tests, where the compiler checks it, that it has the members a Player calls,
// of the types Animation.h names.
TEST_F(EqualizerTest, MeetsTheContractOfAnAnimation) {
  static_assert(internal::IsAnimation<Equalizer>::kValue,
                "Equalizer is an animation a Player can play");
}

// Tests a frame lit in full before the first step: every bar at height 0
// darkens its columns.
TEST_F(EqualizerTest, StartsWithEveryBarDown) {
  Equalizer const equalizer;
  Frame frame;
  frame.SetVoxels();

  equalizer.Draw(frame);

  EXPECT_EQ(frame.GetVoxelsZFast(0, 0), 0x00u);
  EXPECT_EQ(frame.GetVoxelsZFast(7, 7), 0x00u);
}

// Tests seed 1 at the first step: the bars at (0, 0) and (6, 0) rise to the
// heights they draw, 2 and 7.
TEST_F(EqualizerTest, RaisesABarToTheHeightItDraws) {
  Equalizer equalizer;
  StepBy(equalizer, 1u);
  Frame frame;

  equalizer.Draw(frame);

  EXPECT_EQ(frame.GetVoxelsZFast(0, 0), 0x03u);
  EXPECT_EQ(frame.GetVoxelsZFast(6, 0), 0x7Fu);
}

// Tests the other three columns of the bar at (6, 0), 7 high at the first step
// of seed 1.
TEST_F(EqualizerTest, LightsTheFourColumnsOfABar) {
  Equalizer equalizer;
  StepBy(equalizer, 1u);
  Frame frame;

  equalizer.Draw(frame);

  EXPECT_EQ(frame.GetVoxelsZFast(7, 1), 0x7Fu);
  EXPECT_EQ(frame.GetVoxelsZFast(6, 1), 0x7Fu);
  EXPECT_EQ(frame.GetVoxelsZFast(7, 0), 0x7Fu);
}

// Tests the bar at (0, 2), which draws a height of 0 at the first step of seed
// 1.
TEST_F(EqualizerTest, KeepsABarDownThatDrawsNothing) {
  Equalizer equalizer;
  StepBy(equalizer, 1u);
  Frame frame;

  equalizer.Draw(frame);

  EXPECT_EQ(frame.GetVoxelsZFast(0, 2), 0x00u);
}

// Tests the bar at (0, 0) at the second step of seed 1: it draws less than its
// 2 and falls back to 1.
TEST_F(EqualizerTest, LetsABarThatDrawsLessSpringBack) {
  Equalizer equalizer;
  StepBy(equalizer, 2u);
  Frame frame;

  equalizer.Draw(frame);

  EXPECT_EQ(frame.GetVoxelsZFast(0, 0), 0x01u);
}

// Tests the bar at (4, 0) at the third step of seed 1: at 2, it draws 2, no
// higher, and falls back to 1.
TEST_F(EqualizerTest, LetsABarThatDrawsNoHigherSpringBack) {
  Equalizer equalizer;
  StepBy(equalizer, 3u);
  Frame frame;

  equalizer.Draw(frame);

  EXPECT_EQ(frame.GetVoxelsZFast(4, 0), 0x01u);
}

// Tests the bar at (6, 4), which draws the greatest height, 8, at the first
// step of seed 1.
TEST_F(EqualizerTest, RaisesABarToTheTop) {
  Equalizer equalizer;
  StepBy(equalizer, 1u);
  Frame frame;

  equalizer.Draw(frame);

  EXPECT_EQ(frame.GetVoxelsZFast(6, 4), 0xFFu);
}

// Tests the bars, which play on and on: their end is the Playlist's seconds.
TEST(EqualizerNeverDoneTest, IsNeverDone) {
  static_assert(!Equalizer::IsDone(), "the bars play on and on");
  EXPECT_FALSE(Equalizer::IsDone());
}

// Tests the time of a step, also where the compiler computes it.
TEST(EqualizerNeverDoneTest, StepsEach80Milliseconds) {
  static_assert(Equalizer::GetMillisecondsPerStep() == 80u, "80 ms");
  EXPECT_EQ(Equalizer::GetMillisecondsPerStep(), 80u);
}

}  // namespace
}  // namespace ledcube
