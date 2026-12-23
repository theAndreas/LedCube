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

/*!
 * Test that Rain has the members a Player calls, of the types
 * Animation.h names, as the compiler checks.
 */
TEST_F(RainTest, MeetsTheContractOfAnAnimation) {
  static_assert(internal::IsAnimation<Rain>::kValue,
                "Rain is an animation a Player can play");
}

/*!
 * Test that a frame lit in full is dark before the first step, which brings
 * the drops.
 */
TEST_F(RainTest, ShowsNoDropAtFirst) {
  Rain const rain;
  Frame frame;
  frame.SetVoxels();

  rain.Draw(frame);

  EXPECT_EQ(frame.GetVoxelsZ(1, 7), 0x00u);
  EXPECT_EQ(frame.GetVoxelsZ(0, 0), 0x00u);
}

/*!
 * Test that at the first step of seed 1 the first drop comes in at x 1 and
 * y 7.
 */
TEST_F(RainTest, LetsTheFirstDropInAtTheTop) {
  Rain rain;
  StepBy(rain, 1u);
  Frame frame;

  rain.Draw(frame);

  EXPECT_EQ(frame.GetVoxelsZ(1, 7), 0x80u);
}

/*!
 * Test that at the second step of seed 1 the first drop is a layer lower.
 */
TEST_F(RainTest, LetsADropFallALayerAStep) {
  Rain rain;
  StepBy(rain, 2u);
  Frame frame;

  rain.Draw(frame);

  EXPECT_EQ(frame.GetVoxelsZ(1, 7), 0x40u);
}

/*!
 * Test that by step 8 of seed 1 twelve drops have come in, the first at the
 * bottom.
 */
TEST_F(RainTest, LetsADropReachTheBottom) {
  Rain rain;
  StepBy(rain, 8u);
  Frame frame;

  rain.Draw(frame);

  EXPECT_EQ(frame.GetVoxelsZ(1, 7), 0x01u);
  EXPECT_EQ(frame.GetVoxelsZ(0, 3), 0x04u);
  EXPECT_EQ(frame.GetVoxelsZ(7, 7), 0x40u);
}

/*!
 * Test that at step 9 of seed 1, a step after the bottom, the first drop is
 * gone, to come in again elsewhere.
 */
TEST_F(RainTest, TakesADropAwayAfterTheBottom) {
  Rain rain;
  StepBy(rain, 9u);
  Frame frame;

  rain.Draw(frame);

  EXPECT_EQ(frame.GetVoxelsZ(1, 7), 0x00u);
}

/*!
 * Test that at step 11 of seed 1 the drop comes in again at the top, at x 4
 * and y 3.
 */
TEST_F(RainTest, LetsTheDropComeInAgain) {
  Rain rain;
  StepBy(rain, 11u);
  Frame frame;

  rain.Draw(frame);

  EXPECT_EQ(frame.GetVoxelsZ(4, 3), 0x80u);
}

/*!
 * Test that rain, which falls on and on, is never done: its end is the
 * Playlist's seconds.
 */
TEST(RainNeverDoneTest, IsNeverDone) {
  static_assert(!Rain::IsDone(), "rain falls on and on");
  EXPECT_FALSE(Rain::IsDone());
}

/*!
 * Test that a step takes 60 ms where it is made with no time of its own.
 */
TEST(RainNeverDoneTest, StepsEach60Milliseconds) {
  Rain const effect{};

  EXPECT_EQ(effect.GetMillisecondsPerStep(), 60u);
}

/*!
 * Test that a step takes the time it is made with.
 */
TEST(RainNeverDoneTest, StepsEachTimeItIsMadeWith) {
  Rain const effect{25u};

  EXPECT_EQ(effect.GetMillisecondsPerStep(), 25u);
}

}  // namespace
}  // namespace ledcube
