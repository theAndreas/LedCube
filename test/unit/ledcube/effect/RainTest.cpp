// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/effect/Rain.h"

#include <gtest/gtest.h>
#include <stdint.h>

#include "ledcube/Frame.h"
#include "ledcube/animation/Animation.h"
#include "test/support/fixtures/unit/ledcube/effect/RainFixture.h"

namespace ledcube {
namespace {

// Tests, where the compiler checks it, that it has the members a Player calls,
// of the types Animation.h names.
TEST_F(RainTest, MeetsTheContractOfAnAnimation) {
  static_assert(internal::IsAnimation<Rain>::kValue,
                "Rain is an animation a Player can play");
}

// Tests a frame lit in full before the first step, which brings the drops.
TEST_F(RainTest, ShowsNoDropAtFirst) {
  Rain const rain;
  Frame frame;
  frame.SetVoxels();

  rain.Draw(frame);

  EXPECT_EQ(frame.GetVoxelsZFast(1, 7), 0x00u);
  EXPECT_EQ(frame.GetVoxelsZFast(0, 0), 0x00u);
}

// Tests the first step of seed 1, at which the first drop comes in at x 1 and y
// 7.
TEST_F(RainTest, LetsTheFirstDropInAtTheTop) {
  Rain rain;
  StepBy(rain, 1u);
  Frame frame;

  rain.Draw(frame);

  EXPECT_EQ(frame.GetVoxelsZFast(1, 7), 0x80u);
}

// Tests the second step of seed 1: the first drop a layer lower.
TEST_F(RainTest, LetsADropFallALayerAStep) {
  Rain rain;
  StepBy(rain, 2u);
  Frame frame;

  rain.Draw(frame);

  EXPECT_EQ(frame.GetVoxelsZFast(1, 7), 0x40u);
}

// Tests step 8 of seed 1: twelve drops have come in, the first at the bottom.
TEST_F(RainTest, LetsADropReachTheBottom) {
  Rain rain;
  StepBy(rain, 8u);
  Frame frame;

  rain.Draw(frame);

  EXPECT_EQ(frame.GetVoxelsZFast(1, 7), 0x01u);
  EXPECT_EQ(frame.GetVoxelsZFast(0, 3), 0x04u);
  EXPECT_EQ(frame.GetVoxelsZFast(7, 7), 0x40u);
}

// Tests step 9 of seed 1, a step after the bottom: the first drop is gone, to
// come in again elsewhere.
TEST_F(RainTest, TakesADropAwayAfterTheBottom) {
  Rain rain;
  StepBy(rain, 9u);
  Frame frame;

  rain.Draw(frame);

  EXPECT_EQ(frame.GetVoxelsZFast(1, 7), 0x00u);
}

// Tests step 11 of seed 1, at which the drop comes in again at the top, at x 4
// and y 3.
TEST_F(RainTest, LetsTheDropComeInAgain) {
  Rain rain;
  StepBy(rain, 11u);
  Frame frame;

  rain.Draw(frame);

  EXPECT_EQ(frame.GetVoxelsZFast(4, 3), 0x80u);
}

// Tests rain, which falls on and on: its end is the Playlist's seconds.
TEST(RainNeverDoneTest, IsNeverDone) {
  static_assert(!Rain::IsDone(), "rain falls on and on");
  EXPECT_FALSE(Rain::IsDone());
}

// Tests the time of a step, also where the compiler computes it.
TEST(RainNeverDoneTest, StepsEach60Milliseconds) {
  static_assert(Rain::GetMillisecondsPerStep() == 60u, "60 ms");
  EXPECT_EQ(Rain::GetMillisecondsPerStep(), 60u);
}

}  // namespace
}  // namespace ledcube
