// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/effect/Equalizer.h"

#include <gtest/gtest.h>
#include <stdint.h>

#include "ledcube/Frame.h"
#include "ledcube/animation/Animation.h"
#include "ledcube/effect/random.h"

namespace ledcube {
namespace {

static_assert(internal::IsAnimation<Equalizer>::kValue,
              "Equalizer is an animation a Player can play");

void StepBy(Equalizer& equalizer, uint8_t steps) {
  for (uint8_t i{0u}; i < steps; i++) {
    equalizer.Step();
  }
}

// Each test seeds the effects with 1: at the first step the bars, 2 x 2
// columns each, from (0, 0) along x and then y, rise to 2, 5, 1 and 7, the
// one at (0, 2) stays down, and the one at (6, 4) rises to 8; at the second,
// the one at (0, 0) draws less and springs back to 1, while the one at
// (4, 0) rises to 2; at the third, that one draws 2, no higher than it
// stands, and springs back to 1.
class EqualizerTest : public ::testing::Test {
 protected:
  void SetUp() override { SeedEffects(1u); }
};

TEST_F(EqualizerTest, StartsWithEveryBarDown) {
  Equalizer const equalizer;
  Frame frame;
  frame.SetVoxels();

  equalizer.Draw(frame);

  EXPECT_EQ(frame.GetVoxelsZFast(0, 0), 0x00u);
  EXPECT_EQ(frame.GetVoxelsZFast(7, 7), 0x00u);
}

TEST_F(EqualizerTest, RaisesABarToTheHeightItDraws) {
  Equalizer equalizer;
  StepBy(equalizer, 1u);
  Frame frame;

  equalizer.Draw(frame);

  EXPECT_EQ(frame.GetVoxelsZFast(0, 0), 0x03u);
  EXPECT_EQ(frame.GetVoxelsZFast(6, 0), 0x7Fu);
}

TEST_F(EqualizerTest, LightsTheFourColumnsOfABar) {
  Equalizer equalizer;
  StepBy(equalizer, 1u);
  Frame frame;

  equalizer.Draw(frame);

  EXPECT_EQ(frame.GetVoxelsZFast(7, 1), 0x7Fu);
  EXPECT_EQ(frame.GetVoxelsZFast(6, 1), 0x7Fu);
  EXPECT_EQ(frame.GetVoxelsZFast(7, 0), 0x7Fu);
}

TEST_F(EqualizerTest, KeepsABarDownThatDrawsNothing) {
  Equalizer equalizer;
  StepBy(equalizer, 1u);
  Frame frame;

  equalizer.Draw(frame);

  EXPECT_EQ(frame.GetVoxelsZFast(0, 2), 0x00u);
}

TEST_F(EqualizerTest, LetsABarThatDrawsLessSpringBack) {
  Equalizer equalizer;
  StepBy(equalizer, 2u);
  Frame frame;

  equalizer.Draw(frame);

  EXPECT_EQ(frame.GetVoxelsZFast(0, 0), 0x01u);
}

TEST_F(EqualizerTest, LetsABarThatDrawsNoHigherSpringBack) {
  Equalizer equalizer;
  StepBy(equalizer, 3u);
  Frame frame;

  equalizer.Draw(frame);

  EXPECT_EQ(frame.GetVoxelsZFast(4, 0), 0x01u);
}

TEST_F(EqualizerTest, RaisesABarToTheTop) {
  Equalizer equalizer;
  StepBy(equalizer, 1u);
  Frame frame;

  equalizer.Draw(frame);

  EXPECT_EQ(frame.GetVoxelsZFast(6, 4), 0xFFu);
}

TEST(EqualizerNeverDoneTest, IsNeverDone) {
  static_assert(!Equalizer::IsDone(), "the bars play on and on");
  EXPECT_FALSE(Equalizer::IsDone());
}

TEST(EqualizerNeverDoneTest, StepsEach80Milliseconds) {
  static_assert(Equalizer::GetMillisecondsPerStep() == 80u, "80 ms");
  EXPECT_EQ(Equalizer::GetMillisecondsPerStep(), 80u);
}

}  // namespace
}  // namespace ledcube
