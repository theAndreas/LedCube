// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/effect/RocketLaunch.h"

#include <gtest/gtest.h>
#include <stdint.h>

#include "ledcube/Frame.h"
#include "ledcube/animation/Animation.h"
#include "test/support/fixtures/unit/ledcube/effect/RocketLaunchFixture.h"
#include "test/support/frames.h"
#include "test/support/stepping.h"

namespace ledcube {
namespace {

/*!
 * Test that RocketLaunch has the members a Player calls, of the types
 * Animation.h names, as the compiler checks.
 */
TEST_F(RocketLaunchTest, MeetsTheContractOfAnAnimation) {
  static_assert(internal::IsAnimation<RocketLaunch>::value,
                "RocketLaunch is an animation a Player can play");
}

/*!
 * Test that the rocket stands on the ground amid three rings at first: 28
 * voxels each, four fins of two and a body of 2 x 2 x 4 from layer 1 on.
 */
TEST_F(RocketLaunchTest, StandsAmidThreeRings) {
  Frame const frame{SeenAfter<RocketLaunch>(0u)};

  EXPECT_EQ(CountLitInLayer(frame, 0u), 28u + 4u);
  EXPECT_EQ(CountLitInLayer(frame, 1u), 28u + 4u + 4u);
  EXPECT_EQ(CountLitInLayer(frame, 2u), 28u + 4u);
  EXPECT_EQ(frame.GetVoxelsZ(3u, 4u), 0x1Eu);
  EXPECT_EQ(frame.GetVoxelsZ(2u, 5u), 0x03u);
}

/*!
 * Test that a ring goes out each 20 steps, the upper one first, and the last
 * one as the engine starts.
 */
TEST_F(RocketLaunchTest, CountsDownByARingASecond) {
  EXPECT_EQ(SeenAfter<RocketLaunch>(19u).GetVoxelsZ(0u, 0u), 0x07u);
  EXPECT_EQ(SeenAfter<RocketLaunch>(20u).GetVoxelsZ(0u, 0u), 0x03u);
  EXPECT_EQ(SeenAfter<RocketLaunch>(40u).GetVoxelsZ(0u, 0u), 0x01u);
  EXPECT_EQ(SeenAfter<RocketLaunch>(59u).GetVoxelsZ(0u, 0u), 0x01u);
  EXPECT_EQ(SeenAfter<RocketLaunch>(60u).GetVoxelsZ(0u, 0u), 0x00u);
}

/*!
 * Test that the engine burns on the ground for 20 steps, the flame below the
 * body, in smoke: beside the 4 voxels of the flame and the 4 fins the bottom
 * layer shows puffs.
 */
TEST_F(RocketLaunchTest, BurnsInSmokeOnTheGround) {
  Frame const frame{SeenAfter<RocketLaunch>(79u)};

  EXPECT_EQ(frame.GetVoxelsZ(3u, 3u), 0x1Fu);
  EXPECT_GT(CountLitInLayer(frame, 0u), 8u);
  EXPECT_NE(CountLitInLayer(frame, 1u), 0u);
}

/*!
 * Test that the smoke is by chance: that of two in a row differs.
 */
TEST_F(RocketLaunchTest, SmokesByChance) {
  Frame const first{SeenAfter<RocketLaunch>(75u)};
  Frame const second{SeenAfter<RocketLaunch>(75u)};

  EXPECT_NE(CountDiffering(first, second), 0u);
}

/*!
 * Test that it rises by two layers in 16 steps, slowly at first, the flame
 * below it: the top of the body goes from layer 4 to layer 6.
 */
TEST_F(RocketLaunchTest, LiftsOff) {
  EXPECT_EQ(SeenAfter<RocketLaunch>(80u).GetVoxelsZ(3u, 3u), 0x1Fu);
  EXPECT_EQ(SeenAfter<RocketLaunch>(91u).GetVoxelsZ(3u, 3u), 0x1Fu);
  EXPECT_EQ(SeenAfter<RocketLaunch>(92u).GetVoxelsZ(3u, 3u), 0x3Fu);
  EXPECT_EQ(SeenAfter<RocketLaunch>(96u).GetVoxelsZ(3u, 3u), 0x7Eu);
}

/*!
 * Test that its flame flickers in flight, two steps down to the bottom layer
 * and two not.
 */
TEST_F(RocketLaunchTest, FlickersInFlight) {
  EXPECT_EQ(SeenAfter<RocketLaunch>(100u).GetVoxelsZ(4u, 4u), 0x7Eu);
  EXPECT_EQ(SeenAfter<RocketLaunch>(101u).GetVoxelsZ(4u, 4u), 0x7Eu);
  EXPECT_EQ(SeenAfter<RocketLaunch>(102u).GetVoxelsZ(4u, 4u), 0x7Fu);
  EXPECT_EQ(SeenAfter<RocketLaunch>(103u).GetVoxelsZ(4u, 4u), 0x7Fu);
}

/*!
 * Test that stars pass it for 100 steps, and never through it: the columns
 * between its fins, but those of the body, stay dark, and each layer beside it
 * is lit at some time.
 */
TEST_F(RocketLaunchTest, FliesPastTheStars) {
  RocketLaunch effect;
  Frame seen;
  StepBy(effect, 96u);

  for (uint8_t step{0u}; step < 100u; step++) {
    Frame frame;
    effect.Draw(frame);
    AddLit(seen, frame);
    effect.Step();
  }

  EXPECT_EQ(seen.GetVoxelsZ(2u, 3u), 0u);
  EXPECT_EQ(seen.GetVoxelsZ(3u, 5u), 0u);
  EXPECT_EQ(seen.GetVoxelsZ(5u, 5u), 0x0Cu);
  EXPECT_GT(CountLitInLayer(seen, 0u), 14u);
  EXPECT_GT(CountLitInLayer(seen, 7u), 10u);
}

/*!
 * Test that it leaves through the top, and is done once nothing of it is left,
 * after 216 steps.
 */
TEST_F(RocketLaunchTest, LeavesThroughTheTop) {
  RocketLaunch effect;
  Frame last;

  StepBy(effect, 215u);
  bool const done_before{effect.IsDone()};
  effect.Step();
  effect.Draw(last);

  EXPECT_FALSE(done_before);
  EXPECT_TRUE(effect.IsDone());
  EXPECT_EQ(last.GetVoxelsZ(3u, 3u), 0u);
  EXPECT_EQ(last.GetVoxelsZ(2u, 2u), 0u);
}

/*!
 * Test that a step once it is done changes nothing.
 */
TEST_F(RocketLaunchTest, StaysDone) {
  RocketLaunch effect;
  StepBy(effect, 216u);
  Frame done;
  Frame later;

  effect.Draw(done);
  StepBy(effect, 50u);
  effect.Draw(later);

  EXPECT_TRUE(effect.IsDone());
  EXPECT_EQ(CountDiffering(done, later), 0u);
}

/*!
 * Test that 75 steps in it draws the same on a frame with every voxel lit as on
 * a dark one.
 */
TEST_F(RocketLaunchTest, DarkensWhatTheFrameHeld) {
  RocketLaunch effect;
  StepBy(effect, 75u);
  Frame dark;
  Frame lit;
  lit.SetVoxels();

  effect.Draw(dark);
  effect.Draw(lit);

  EXPECT_NE(CountLit(dark), 0u);
  EXPECT_EQ(CountDiffering(dark, lit), 0u);
}

/*!
 * Test that a step takes 50 ms where it is made with no time of its own.
 */
TEST_F(RocketLaunchTest, StepsEach50Milliseconds) {
  RocketLaunch const effect;

  EXPECT_EQ(effect.GetMillisecondsPerStep(), 50u);
}

/*!
 * Test that a step takes the time it is made with.
 */
TEST_F(RocketLaunchTest, StepsEachTimeItIsMadeWith) {
  RocketLaunch const effect{25u};

  EXPECT_EQ(effect.GetMillisecondsPerStep(), 25u);
}

}  // namespace
}  // namespace ledcube
