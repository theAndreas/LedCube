// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/effect/DigitalRain.h"

#include <gtest/gtest.h>
#include <stdint.h>

#include "ledcube/Frame.h"
#include "ledcube/animation/Animation.h"
#include "ledcube/picture/Picture.h"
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

  EXPECT_EQ(frame.GetVoxelsZ(1, 7), 0x00u);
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

  EXPECT_EQ(frame.GetVoxelsZ(1, 7), 0xE0u);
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

  EXPECT_EQ(frame.GetVoxelsZ(0, 3), 0x80u);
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

  EXPECT_EQ(frame.GetVoxelsZ(1, 7), 0x07u);
}

/*!
 * Test that it draws on a picture, as a Player does where the cube shows one.
 */
TEST_F(DigitalRainTest, DrawsAtLevels) {
  static_assert(internal::HasPictureDraw<DigitalRain>::kValue,
                "DigitalRain draws on a picture");
}

/*!
 * Test that before the first step a picture lit in full is drawn dark.
 */
TEST_F(DigitalRainTest, ShowsNoStreakOnAPictureAtFirst) {
  DigitalRain const rain;
  Picture picture;
  picture.Draw(Pen{kMaxLevel}, [](Frame& frame) { frame.SetVoxels(); });

  rain.Draw(picture);

  EXPECT_EQ(LevelsAt(picture, 1u, 7u),
            (Levels{0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u}));
}

/*!
 * Test that with seed 1, eight steps in, the head of the first streak is at the
 * bottom at the full level, and its tail of four above it fades: 6, 3, 2, 1.
 */
TEST_F(DigitalRainTest, DrawsATailThatFadesAboveEachHead) {
  DigitalRain rain;
  StepBy(rain, 8u);
  Picture picture;

  rain.Draw(picture);

  EXPECT_EQ(LevelsAt(picture, 1u, 7u),
            (Levels{kMaxLevel, 6u, 3u, 2u, 1u, 0u, 0u, 0u}));
}

/*!
 * Test that with seed 1, three steps in, the tail of the first streak, its
 * head in layer 5, is cut at the top.
 */
TEST_F(DigitalRainTest, CutsTheFadingTailAtTheTop) {
  DigitalRain rain;
  StepBy(rain, 3u);
  Picture picture;

  rain.Draw(picture);

  EXPECT_EQ(LevelsAt(picture, 1u, 7u),
            (Levels{0u, 0u, 0u, 0u, 0u, kMaxLevel, 6u, 3u}));
}

/*!
 * Test that where the tail of a streak falls on a voxel of another in the same
 * column, the voxel keeps the brighter level of the two.
 *
 * With seed 1, 52 steps in, two streaks fall at x 3 and y 3: the one drawn
 * first with its head in layer 6, the one drawn after in layer 3, whose tail
 * of 2 and 1 falls on the first's 10 and 6.
 */
TEST_F(DigitalRainTest, KeepsTheBrighterLevelWhereTwoStreaksMeet) {
  DigitalRain rain;
  StepBy(rain, 52u);
  Picture picture;

  rain.Draw(picture);

  EXPECT_EQ(LevelsAt(picture, 3u, 3u),
            (Levels{0u, 0u, 0u, kMaxLevel, 6u, 3u, kMaxLevel, 6u}));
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
 * Test that a step takes 50 ms where it is made with no time of its own.
 */
TEST(DigitalRainNeverDoneTest, StepsEach50Milliseconds) {
  DigitalRain const effect{};

  EXPECT_EQ(effect.GetMillisecondsPerStep(), 50u);
}

/*!
 * Test that a step takes the time it is made with.
 */
TEST(DigitalRainNeverDoneTest, StepsEachTimeItIsMadeWith) {
  DigitalRain const effect{25u};

  EXPECT_EQ(effect.GetMillisecondsPerStep(), 25u);
}

}  // namespace
}  // namespace ledcube
