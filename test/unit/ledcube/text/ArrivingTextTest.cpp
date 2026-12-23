// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/text/ArrivingText.h"

#include <gtest/gtest.h>
#include <stdint.h>
#include <utl/string_view.h>

#include "Arduino.h"
#include "ledcube/Frame.h"
#include "test/support/fixtures/unit/ledcube/text/ArrivingTextFixture.h"
#include "test/support/ring_rows.h"

namespace ledcube {
namespace {

/*!
 * Test that before its first step the text shows the last column of its
 * first character at the corner of the front and the left, x = 0 and y = 0,
 * and nothing else: the character comes in there, its last column first.
 */
TEST(ArrivingTextTest, BringsInTheLastColumnAtTheFrontLeftCorner) {
  ArrivingText const text{F("L"), kStep};
  Frame frame;
  frame.SetVoxels();

  text.Draw(frame);

  EXPECT_EQ(ReadAlongX(frame, kLeft),
            (Row{{kLastOfL, 0u, 0u, 0u, 0u, 0u, 0u, 0u}}));
  EXPECT_EQ(ReadAlongY(frame, kFront),
            (Row{{kLastOfL, 0u, 0u, 0u, 0u, 0u, 0u, 0u}}));
  EXPECT_EQ(ReadAlongY(frame, kBack), Row{});
  EXPECT_EQ(ReadAlongX(frame, kRight), Row{});
  EXPECT_TRUE(IsDarkInside(frame));
}

/*!
 * Test that after 5 steps the character runs along the left side towards the
 * back, a column each step, whole at x = 2 to 5, its last column ahead.
 */
TEST(ArrivingTextTest, RunsAlongTheLeftTowardsTheBack) {
  ArrivingText text{F("L"), kStep};
  Frame frame;
  StepTimes(text, 5u);

  text.Draw(frame);

  EXPECT_EQ(ReadAlongX(frame, kLeft),
            (Row{{0u, 0u, 0xFEu, 0x02u, 0x02u, 0x02u, 0u, 0u}}));
  EXPECT_TRUE(IsDarkInside(frame));
}

/*!
 * Test that after 8 steps the character turns the corner of the left and the
 * back: its first two columns on the left, its third on the corner, its last
 * on the back at y = 1.
 */
TEST(ArrivingTextTest, TurnsTheCornerOntoTheBack) {
  ArrivingText text{F("L"), kStep};
  Frame frame;
  StepTimes(text, 8u);

  text.Draw(frame);

  EXPECT_EQ(ReadAlongX(frame, kLeft),
            (Row{{0u, 0u, 0u, 0u, 0u, 0xFEu, 0x02u, 0x02u}}));
  EXPECT_EQ(ReadAlongY(frame, kBack),
            (Row{{0x02u, 0x02u, 0u, 0u, 0u, 0u, 0u, 0u}}));
}

/*!
 * Test that after its run the character stands in the middle of the back,
 * read from the front, as FlyingText shows it there, the rest dark.
 */
TEST(ArrivingTextTest, StandsInTheMiddleOfTheBackAfterItsRun) {
  ArrivingText text{F("L"), kStep};
  Frame frame;
  StepTimes(text, kRunOfL);

  text.Draw(frame);

  EXPECT_EQ(ReadAlongY(frame, kBack), kL);
  EXPECT_TRUE(IsDarkBesides(frame, kBack));
}

/*!
 * Test that 3 steps after its run the character has flown 3 planes forward,
 * to x = 4.
 */
TEST(ArrivingTextTest, FliesAPlaneForwardEachStep) {
  ArrivingText text{F("L"), kStep};
  Frame frame;
  StepTimes(text, kRunOfL + 3u);

  text.Draw(frame);

  EXPECT_EQ(ReadAlongY(frame, 4u), kL);
  EXPECT_TRUE(IsDarkBesides(frame, 4u));
}

/*!
 * Test that 7 steps after its run the character has reached the front.
 */
TEST(ArrivingTextTest, ReachesTheFrontAfterSevenSteps) {
  ArrivingText text{F("L"), kStep};
  Frame frame;
  StepTimes(text, kRunOfL + kFlight);

  text.Draw(frame);

  EXPECT_EQ(ReadAlongY(frame, kFront), kL);
  EXPECT_TRUE(IsDarkBesides(frame, kFront));
}

/*!
 * Test that a text in RAM arrives as one in flash: after its run and 7 steps
 * of flight, 'L' stands at the front.
 */
TEST(ArrivingTextTest, BringsATextInRam) {
  RamArrivingText text{utl::string_view{"L"}, kStep};
  Frame frame;
  StepTimes(text, kRunOfL + kFlight);

  text.Draw(frame);

  EXPECT_EQ(ReadAlongY(frame, kFront), kL);
  EXPECT_TRUE(IsDarkBesides(frame, kFront));
}

/*!
 * Test that at the front the character flashes three times, each a step dark
 * and a step lit, and is not done during them.
 */
TEST(ArrivingTextTest, FlashesThreeTimesAtTheFront) {
  ArrivingText text{F("L"), kStep};
  Frame frame;
  StepTimes(text, kRunOfL + kFlight);

  for (uint8_t flash{0u}; flash < 3u; flash++) {
    text.Step();
    text.Draw(frame);
    EXPECT_EQ(ReadAlongY(frame, kFront), Row{}) << "flash " << +flash;
    EXPECT_TRUE(IsDarkBesides(frame, kFront)) << "flash " << +flash;

    text.Step();
    text.Draw(frame);
    EXPECT_EQ(ReadAlongY(frame, kFront), kL) << "flash " << +flash;
    EXPECT_FALSE(text.IsDone()) << "flash " << +flash;
  }
}

/*!
 * Test that the step after the flashes brings the next character in at the
 * corner of the front and the left, its last column first, the first gone.
 */
TEST(ArrivingTextTest, BringsInTheNextCharacterAfterTheFlashes) {
  ArrivingText text{F("LF"), kStep};
  Frame frame;
  StepTimes(text, kRunOfL + kFlight + kFlashes + 1u);

  text.Draw(frame);

  EXPECT_EQ(ReadAlongX(frame, kLeft),
            (Row{{kLastOfF, 0u, 0u, 0u, 0u, 0u, 0u, 0u}}));
  EXPECT_EQ(ReadAlongY(frame, kFront),
            (Row{{kLastOfF, 0u, 0u, 0u, 0u, 0u, 0u, 0u}}));
  EXPECT_TRUE(IsDarkInside(frame));
  EXPECT_FALSE(text.IsDone());
}

/*!
 * Test that the text is done the step after the last character's flashes, a
 * lit frame drawn dark.
 */
TEST(ArrivingTextTest, IsDoneOnceTheLastCharacterHasFlashed) {
  ArrivingText text{F("L"), kStep};
  Frame frame;
  frame.SetVoxels();
  StepTimes(text, kRunOfL + kFlight + kFlashes + 1u);

  text.Draw(frame);

  EXPECT_TRUE(text.IsDone());
  EXPECT_TRUE(IsDark(frame));
}

/*!
 * Test that steps past the end neither start the text again nor light a
 * voxel.
 */
TEST(ArrivingTextTest, StaysDoneAndDarkOnceTheLastCharacterHasFlashed) {
  ArrivingText text{F("L"), kStep};
  Frame frame;
  StepTimes(text, 2u * (kRunOfL + kFlight + kFlashes + 1u));

  text.Draw(frame);

  EXPECT_TRUE(text.IsDone());
  EXPECT_TRUE(IsDark(frame));
}

/*!
 * Test that '!', a column wide, runs 10 steps, from the corner to y = 3 of
 * the back, where FlyingText places it in the middle.
 */
TEST(ArrivingTextTest, RunsANarrowCharacterToTheMiddleOfTheBack) {
  ArrivingText text{F("!"), kStep};
  Frame frame;
  StepTimes(text, 10u);

  text.Draw(frame);

  EXPECT_EQ(ReadAlongY(frame, kBack),
            (Row{{0u, 0u, 0u, 0xFAu, 0u, 0u, 0u, 0u}}));
  EXPECT_TRUE(IsDarkBesides(frame, kBack));

  text.Step();
  text.Draw(frame);
  EXPECT_EQ(ReadAlongY(frame, 6u), (Row{{0u, 0u, 0u, 0xFAu, 0u, 0u, 0u, 0u}}));
}

/*!
 * Test that of '#', five columns wide, only its last column shows before the
 * first step: the four before it have not yet come in at the corner.
 */
TEST(ArrivingTextTest, ShowsOnlyTheColumnsThatHaveComeIn) {
  ArrivingText const text{F("#"), kStep};
  Frame frame;

  text.Draw(frame);

  EXPECT_EQ(ReadAlongY(frame, kFront),
            (Row{{0x28u, 0u, 0u, 0u, 0u, 0u, 0u, 0u}}));
  EXPECT_EQ(ReadAlongX(frame, kLeft),
            (Row{{0x28u, 0u, 0u, 0u, 0u, 0u, 0u, 0u}}));
}

/*!
 * Test that the euro sign, which the font has no glyph for, before 'L' is
 * skipped: 'L' is the first to come in.
 */
TEST(ArrivingTextTest, SkipsACharacterTheFontHasNoGlyphForAtTheStart) {
  ArrivingText text{F("\xE2\x82\xAC"
                      "L"),
                    kStep};
  Frame frame;
  StepTimes(text, kRunOfL);

  text.Draw(frame);

  EXPECT_EQ(ReadAlongY(frame, kBack), kL);
}

/*!
 * Test that 0x01, which the font has no glyph for, between 'L' and 'F' is
 * skipped: after the flashes of 'L' comes 'F'.
 */
TEST(ArrivingTextTest, SkipsACharacterTheFontHasNoGlyphForInBetween) {
  ArrivingText text{F("L\x01"
                      "F"),
                    kStep};
  Frame frame;
  StepTimes(text, kRunOfL + kFlight + kFlashes + 1u);

  text.Draw(frame);

  EXPECT_EQ(ReadAlongX(frame, kLeft),
            (Row{{kLastOfF, 0u, 0u, 0u, 0u, 0u, 0u, 0u}}));
}

/*!
 * Test that a text of the euro sign alone is done before its first step, a
 * lit frame drawn dark.
 */
TEST(ArrivingTextTest, IsDoneAtOnceForATextWithoutAGlyph) {
  ArrivingText const text{F("\xE2\x82\xAC"), kStep};
  Frame frame;
  frame.SetVoxels();

  text.Draw(frame);

  EXPECT_TRUE(text.IsDone());
  EXPECT_TRUE(IsDark(frame));
}

/*!
 * Test that the empty text, which has no character to bring in, is done at
 * once.
 */
TEST(ArrivingTextTest, IsDoneAtOnceForAnEmptyText) {
  ArrivingText const text{F(""), kStep};

  EXPECT_TRUE(text.IsDone());
}

/*!
 * Test that the time of a step, which the Player waits, is handed back as
 * given.
 */
TEST(ArrivingTextTest, StepsInTheTimeItIsGiven) {
  ArrivingText const text{F("L"), kStep};

  EXPECT_EQ(text.GetMillisecondsPerStep(), kStep);
}

}  // namespace
}  // namespace ledcube
