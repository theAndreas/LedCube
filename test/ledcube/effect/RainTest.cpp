// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/effect/Rain.h"

#include <gtest/gtest.h>
#include <stdint.h>

#include "ledcube/Frame.h"
#include "ledcube/animation/Animation.h"
#include "ledcube/effect/random.h"

namespace ledcube {
namespace {

static_assert(internal::IsAnimation<Rain>::kValue,
              "Rain is an animation a Player can play");

void StepBy(Rain& rain, uint8_t steps) {
  for (uint8_t i{0u}; i < steps; i++) {
    rain.Step();
  }
}

// Each test seeds the effects with 1, so that it knows the drops: the first
// to come in falls at x 1 and y 7.
class RainTest : public ::testing::Test {
 protected:
  void SetUp() override { SeedEffects(1u); }
};

TEST_F(RainTest, ShowsNoDropAtFirst) {
  Rain const rain;
  Frame frame;
  frame.SetVoxels();

  rain.Draw(frame);

  EXPECT_EQ(frame.GetVoxelsZFast(1, 7), 0x00u);
  EXPECT_EQ(frame.GetVoxelsZFast(0, 0), 0x00u);
}

TEST_F(RainTest, LetsTheFirstDropInAtTheTop) {
  Rain rain;
  StepBy(rain, 1u);
  Frame frame;

  rain.Draw(frame);

  EXPECT_EQ(frame.GetVoxelsZFast(1, 7), 0x80u);
}

TEST_F(RainTest, LetsADropFallALayerAStep) {
  Rain rain;
  StepBy(rain, 2u);
  Frame frame;

  rain.Draw(frame);

  EXPECT_EQ(frame.GetVoxelsZFast(1, 7), 0x40u);
}

// After 8 steps twelve drops have come in, the first at the bottom.
TEST_F(RainTest, LetsADropReachTheBottom) {
  Rain rain;
  StepBy(rain, 8u);
  Frame frame;

  rain.Draw(frame);

  EXPECT_EQ(frame.GetVoxelsZFast(1, 7), 0x01u);
  EXPECT_EQ(frame.GetVoxelsZFast(0, 3), 0x04u);
  EXPECT_EQ(frame.GetVoxelsZFast(7, 7), 0x40u);
}

// A step after the bottom the drop is gone, to come in again elsewhere.
TEST_F(RainTest, TakesADropAwayAfterTheBottom) {
  Rain rain;
  StepBy(rain, 9u);
  Frame frame;

  rain.Draw(frame);

  EXPECT_EQ(frame.GetVoxelsZFast(1, 7), 0x00u);
}

TEST_F(RainTest, LetsTheDropComeInAgain) {
  Rain rain;
  StepBy(rain, 11u);
  Frame frame;

  rain.Draw(frame);

  EXPECT_EQ(frame.GetVoxelsZFast(4, 3), 0x80u);
}

TEST(RainNeverDoneTest, IsNeverDone) {
  static_assert(!Rain::IsDone(), "rain falls on and on");
  EXPECT_FALSE(Rain::IsDone());
}

TEST(RainNeverDoneTest, StepsEach60Milliseconds) {
  static_assert(Rain::GetMillisecondsPerStep() == 60u, "60 ms");
  EXPECT_EQ(Rain::GetMillisecondsPerStep(), 60u);
}

}  // namespace
}  // namespace ledcube
