// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/effect/AnalogClock.h"

#include <gtest/gtest.h>

#include "ledcube/Frame.h"
#include "ledcube/animation/Animation.h"
#include "ledcube/text/TimeOfDay.h"
#include "test/support/fixtures/unit/ledcube/effect/AnalogClockFixture.h"
#include "test/support/frames.h"

namespace ledcube {
namespace {

/*!
 * Test that AnalogClock has the members a Player calls, of the types
 * Animation.h names, as the compiler checks.
 */
TEST(AnalogClockTest, MeetsTheContractOfAnAnimation) {
  static_assert(internal::IsAnimation<AnalogClock>::kValue,
                "AnalogClock is an animation a Player can play");
}

/*!
 * Test that the clock is not done before its step.
 */
TEST(AnalogClockTest, IsNotDoneAtFirst) {
  AnalogClock const clock{TimeOfDay{3u, 0u}};

  EXPECT_FALSE(clock.IsDone());
}

/*!
 * Test that the clock shows its time for one step of 10 s, also where the
 * compiler computes it.
 */
TEST(AnalogClockTest, ShowsTheTimeFor10Seconds) {
  static_assert(AnalogClock::GetMillisecondsPerStep() == 10000u,
                "a step of 10 s");
  EXPECT_EQ(AnalogClock::GetMillisecondsPerStep(), 10000u);
}

/*!
 * Test that at 3:00 the minute hand points up to the mark of 12 and the hour
 * hand, three voxels long, to the right, up to the mark of 3, on the front
 * face, with the marks of 6 and 9 at the edge.
 */
TEST(AnalogClockTest, ShowsThreeOClockOnTheFrontFace) {
  AnalogClock const clock{TimeOfDay{3u, 0u}};

  FacePicture const face{FaceDrawnBy(clock)};

  EXPECT_EQ(face,
            (FacePicture{{"....#...", "....#...", "....#...", "#...####",
                          "........", "........", "........", "....#..."}}));
}

/*!
 * Test that at 2:00 the hour hand points up to the right, between the
 * minute hand and the mark of 3, not as at 3:00.
 */
TEST(AnalogClockTest, ShowsTwoOClockApartFromThree) {
  AnalogClock const clock{TimeOfDay{2u, 0u}};

  FacePicture const face{FaceDrawnBy(clock)};

  EXPECT_EQ(face,
            (FacePicture{{"....#...", "....#...", "....###.", "#...#..#",
                          "........", "........", "........", "....#..."}}));
}

/*!
 * Test that at 6:00 the hour hand points down, below the minute hand that
 * points up.
 */
TEST(AnalogClockTest, ShowsSixOClockAsALineDownTheMiddle) {
  AnalogClock const clock{TimeOfDay{6u, 0u}};

  FacePicture const face{FaceDrawnBy(clock)};

  EXPECT_EQ(face,
            (FacePicture{{"....#...", "....#...", "....#...", "#...#..#",
                          "....#...", "....#...", "....#...", "....#..."}}));
}

/*!
 * Test that at 10:10 the minute hand points up to the right towards 2 and
 * the hour hand up to the left, towards 10, not along the row of 9.
 */
TEST(AnalogClockTest, ShowsTenPastTen) {
  AnalogClock const clock{TimeOfDay{10u, 10u}};

  FacePicture const face{FaceDrawnBy(clock)};

  EXPECT_EQ(face,
            (FacePicture{{"....#...", "........", ".#....##", "#.####.#",
                          "........", "........", "........", "....#..."}}));
}

/*!
 * Test that the clock lights the front face alone.
 */
TEST(AnalogClockTest, LightsNothingBehindTheFrontFace) {
  AnalogClock const clock{TimeOfDay{10u, 10u}};
  Frame frame;

  clock.Draw(frame);

  EXPECT_EQ(LitPlanesAlongX(frame), 0x01u);
}

/*!
 * Test that drawing on a frame lit in full darkens all of it but the clock.
 */
TEST(AnalogClockTest, DarkensWhatItFindsFirst) {
  AnalogClock const clock{TimeOfDay{3u, 0u}};
  Frame frame;
  frame.SetVoxels();

  clock.Draw(frame);

  EXPECT_EQ(CountLit(frame), 9u);
}

/*!
 * Test that the clock is done after its step and still shows its time then,
 * as a Player draws it once done.
 */
TEST(AnalogClockTest, IsDoneAfterItsStepAndShowsTheTimeStill) {
  AnalogClock clock{TimeOfDay{3u, 0u}};
  FacePicture const before{FaceDrawnBy(clock)};

  clock.Step();

  EXPECT_TRUE(clock.IsDone());
  EXPECT_EQ(FaceDrawnBy(clock), before);
}

/*!
 * Test that a time beyond the day, by its hours or its minutes, shows the
 * four marks alone, without hands.
 */
TEST_P(AnalogClockBeyondTheDayTest, ShowsTheMarksAlone) {
  AnalogClock const clock{GetParam().time};

  FacePicture const face{FaceDrawnBy(clock)};

  EXPECT_EQ(face,
            (FacePicture{{"....#...", "........", "........", "#......#",
                          "........", "........", "........", "....#..."}}));
}

INSTANTIATE_TEST_SUITE_P(
    Times, AnalogClockBeyondTheDayTest,
    ::testing::Values(BeyondTheDayCase{"Hour24", TimeOfDay{24u, 0u}},
                      BeyondTheDayCase{"Minute60", TimeOfDay{12u, 60u}}),
    NameOfBeyondTheDay);

/*!
 * Test that the hour hand turns once in 12 hours, clockwise from 12, moved on
 * by the minutes, and an hour of the afternoon as the same of the morning.
 */
TEST_P(HourAngleOfTest, TurnsOnceIn12Hours) {
  AngleOfTimeCase const& sample{GetParam()};

  EXPECT_EQ(internal::HourAngleOf(sample.time), sample.expected);
}

// (hours % 12 * 60 + minutes) * 256 / 720, rounded down.
INSTANTIATE_TEST_SUITE_P(
    Times, HourAngleOfTest,
    ::testing::Values(
        AngleOfTimeCase{"Midnight", TimeOfDay{0u, 0u}, 0u},
        AngleOfTimeCase{"Three", TimeOfDay{3u, 0u}, 64u},
        AngleOfTimeCase{"Six", TimeOfDay{6u, 0u}, 128u},
        AngleOfTimeCase{"Nine", TimeOfDay{9u, 0u}, 192u},
        AngleOfTimeCase{"HalfPastTwelve", TimeOfDay{12u, 30u}, 10u},
        AngleOfTimeCase{"Fifteen", TimeOfDay{15u, 0u}, 64u},
        AngleOfTimeCase{"TheLastMinute", TimeOfDay{23u, 59u}, 255u}),
    NameOfAngleOfTime);

/*!
 * Test that the minute hand turns once an hour, clockwise from 12.
 */
TEST_P(MinuteAngleOfTest, TurnsOnceAnHour) {
  AngleOfTimeCase const& sample{GetParam()};

  EXPECT_EQ(internal::MinuteAngleOf(sample.time), sample.expected);
}

// Minutes * 256 / 60, rounded down.
INSTANTIATE_TEST_SUITE_P(
    Times, MinuteAngleOfTest,
    ::testing::Values(AngleOfTimeCase{"Zero", TimeOfDay{7u, 0u}, 0u},
                      AngleOfTimeCase{"AQuarter", TimeOfDay{7u, 15u}, 64u},
                      AngleOfTimeCase{"AHalf", TimeOfDay{7u, 30u}, 128u},
                      AngleOfTimeCase{"ThreeQuarters", TimeOfDay{7u, 45u},
                                      192u},
                      AngleOfTimeCase{"TheLast", TimeOfDay{7u, 59u}, 251u}),
    NameOfAngleOfTime);

}  // namespace
}  // namespace ledcube
