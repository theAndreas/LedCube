// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/effect/DigitalRain.h"

#include <gtest/gtest.h>
#include <stdint.h>

#include "ledcube/Frame.h"
#include "ledcube/animation/Animation.h"
#include "test/support/fixtures/unit/ledcube/effect/DigitalRainFixture.h"

namespace ledcube {
namespace {

/*!
 * Test that it has, where the compiler checks it, the members a Player calls,
 * of the types Animation.h names.
 */
TEST_F(DigitalRainTest, MeetsTheContractOfAnAnimation) {
  static_assert(internal::IsAnimation<DigitalRain>::kValue,
                "DigitalRain is an animation a Player can play");
}

/*!
 * Test that before the first step, which brings the drops, a frame lit in full
 * is drawn dark.
 */
TEST_F(DigitalRainTest, ShowsNoStreakAtFirst) {
  DigitalRain const rain;
  Frame frame;
  frame.SetVoxels();

  rain.Draw(frame);

  EXPECT_EQ(frame.GetVoxelsZFast(1, 7), 0x00u);
}

/*!
 * Test that with seed 1, three steps in, the head of the first streak, at x 1
 * and y 7, is in layer 5, its tail of two above it.
 */
TEST_F(DigitalRainTest, DrawsATailOfTwoAboveEachHead) {
  DigitalRain rain;
  StepBy(rain, 3u);
  Frame frame;

  rain.Draw(frame);

  EXPECT_EQ(frame.GetVoxelsZFast(1, 7), 0xE0u);
}

/*!
 * Test that with seed 1, three steps in, the second streak, just come in at the
 * top at (0, 3), is drawn without its tail, still above the cube.
 */
TEST_F(DigitalRainTest, CutsTheTailAtTheTop) {
  DigitalRain rain;
  StepBy(rain, 3u);
  Frame frame;

  rain.Draw(frame);

  EXPECT_EQ(frame.GetVoxelsZFast(0, 3), 0x80u);
}

/*!
 * Test that with seed 1, eight steps in, the head of the first streak is at the
 * bottom, its tail in layers 1 and 2.
 */
TEST_F(DigitalRainTest, DrawsTheTailAboveTheHeadAtTheBottom) {
  DigitalRain rain;
  StepBy(rain, 8u);
  Frame frame;

  rain.Draw(frame);

  EXPECT_EQ(frame.GetVoxelsZFast(1, 7), 0x07u);
}

/*!
 * Test that digital rain falls on and on, never done: its end is the Playlist's
 * seconds.
 */
TEST(DigitalRainNeverDoneTest, IsNeverDone) {
  static_assert(!DigitalRain::IsDone(), "digital rain falls on and on");
  EXPECT_FALSE(DigitalRain::IsDone());
}

/*!
 * Test that a step takes 50 ms, also where the compiler computes it.
 */
TEST(DigitalRainNeverDoneTest, StepsEach50Milliseconds) {
  static_assert(DigitalRain::GetMillisecondsPerStep() == 50u, "50 ms");
  EXPECT_EQ(DigitalRain::GetMillisecondsPerStep(), 50u);
}

}  // namespace
}  // namespace ledcube
