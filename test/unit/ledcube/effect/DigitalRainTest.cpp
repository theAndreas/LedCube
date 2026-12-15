// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/effect/DigitalRain.h"

#include <gtest/gtest.h>
#include <stdint.h>

#include "ledcube/Frame.h"
#include "ledcube/animation/Animation.h"
#include "ledcube/effect/random.h"

namespace ledcube {
namespace {

static_assert(internal::IsAnimation<DigitalRain>::kValue,
              "DigitalRain is an animation a Player can play");

void StepBy(DigitalRain& rain, uint8_t steps) {
  for (uint8_t i{0u}; i < steps; i++) {
    rain.Step();
  }
}

// Each test seeds the effects with 1: the streaks fall where Rain's drops
// do, the first at x 1 and y 7.
class DigitalRainTest : public ::testing::Test {
 protected:
  void SetUp() override { SeedEffects(1u); }
};

TEST_F(DigitalRainTest, ShowsNoStreakAtFirst) {
  DigitalRain const rain;
  Frame frame;
  frame.SetVoxels();

  rain.Draw(frame);

  EXPECT_EQ(frame.GetVoxelsZFast(1, 7), 0x00u);
}

// Three steps in, the head of the first streak at layer 5 and its tail of two
// above it.
TEST_F(DigitalRainTest, DrawsATailOfTwoAboveEachHead) {
  DigitalRain rain;
  StepBy(rain, 3u);
  Frame frame;

  rain.Draw(frame);

  EXPECT_EQ(frame.GetVoxelsZFast(1, 7), 0xE0u);
}

// Three steps in, the second streak just come in at the top, its tail still
// above the cube.
TEST_F(DigitalRainTest, CutsTheTailAtTheTop) {
  DigitalRain rain;
  StepBy(rain, 3u);
  Frame frame;

  rain.Draw(frame);

  EXPECT_EQ(frame.GetVoxelsZFast(0, 3), 0x80u);
}

TEST_F(DigitalRainTest, DrawsTheTailAboveTheHeadAtTheBottom) {
  DigitalRain rain;
  StepBy(rain, 8u);
  Frame frame;

  rain.Draw(frame);

  EXPECT_EQ(frame.GetVoxelsZFast(1, 7), 0x07u);
}

TEST(DigitalRainNeverDoneTest, IsNeverDone) {
  static_assert(!DigitalRain::IsDone(), "digital rain falls on and on");
  EXPECT_FALSE(DigitalRain::IsDone());
}

TEST(DigitalRainNeverDoneTest, StepsEach50Milliseconds) {
  static_assert(DigitalRain::GetMillisecondsPerStep() == 50u, "50 ms");
  EXPECT_EQ(DigitalRain::GetMillisecondsPerStep(), 50u);
}

}  // namespace
}  // namespace ledcube
