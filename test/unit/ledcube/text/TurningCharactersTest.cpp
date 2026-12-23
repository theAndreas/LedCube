// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/text/TurningCharacters.h"

#include <gtest/gtest.h>
#include <utl/string_view.h>

#include "Arduino.h"
#include "ledcube/Frame.h"
#include "test/support/fixtures/unit/ledcube/text/TurningCharactersFixture.h"
#include "test/support/ring_rows.h"

namespace ledcube {
namespace {

/*!
 * Test that before its first step the text shows its first character in the
 * middle of the front and its second in the middle of the back, each reading
 * from outside, the sides and the inside dark.
 */
TEST(TurningCharactersTest, ShowsAPairOnTheFrontAndTheBack) {
  TurningCharacters const text{F("LF"), kStep};
  Frame frame;

  text.Draw(frame);

  EXPECT_EQ(ReadAlongY(frame, kFront), kLOnTheFront);
  EXPECT_EQ(ReadAlongY(frame, kBack), kFOnTheBack);
  EXPECT_EQ(ReadAlongX(frame, kLeft), kDarkRow);
  EXPECT_EQ(ReadAlongX(frame, kRight), kDarkRow);
  EXPECT_TRUE(IsDarkInside(frame));
}

/*!
 * Test that Draw() darkens a lit frame but for the pair.
 */
TEST(TurningCharactersTest, DarkensTheFrameBesidesThePair) {
  TurningCharacters const text{F("LF"), kStep};
  Frame frame;
  frame.SetVoxels();

  text.Draw(frame);

  EXPECT_EQ(ReadAlongY(frame, kFront), kLOnTheFront);
  EXPECT_EQ(ReadAlongY(frame, kBack), kFOnTheBack);
  EXPECT_EQ(ReadAlongX(frame, kLeft), kDarkRow);
  EXPECT_EQ(ReadAlongX(frame, kRight), kDarkRow);
  EXPECT_TRUE(IsDarkInside(frame));
}

/*!
 * Test that at step 7, the last of the 8 the pair holds from the start, it
 * stands where it started.
 */
TEST(TurningCharactersTest, HoldsThePairForEightSteps) {
  TurningCharacters text{F("LF"), kStep};
  Frame frame;
  StepTimes(text, kHold - 1u);

  text.Draw(frame);

  EXPECT_EQ(ReadAlongY(frame, kFront), kLOnTheFront);
  EXPECT_EQ(ReadAlongY(frame, kBack), kFOnTheBack);
}

/*!
 * Test that step 8, after the hold, turns the pair by a column, each character
 * towards its left read from outside: on the front towards y = 0, on the back
 * towards y = 7.
 */
TEST(TurningCharactersTest, TurnsByAColumnAfterTheHold) {
  TurningCharacters text{F("LF"), kStep};
  Frame frame;
  StepTimes(text, kHold);

  text.Draw(frame);

  EXPECT_EQ(ReadAlongY(frame, kFront),
            (Row{{0u, 0xFEu, 0x02u, 0x02u, 0x02u, 0u, 0u, 0u}}));
  EXPECT_EQ(ReadAlongY(frame, kBack),
            (Row{{0u, 0u, 0u, 0x80u, 0x90u, 0x90u, 0xFEu, 0u}}));
}

/*!
 * Test that a text in RAM turns as one in flash: after the hold, the pair "LF"
 * has turned by a column.
 */
TEST(TurningCharactersTest, TurnsATextInRam) {
  RamTurningCharacters text{utl::string_view{"LF"}, kStep};
  Frame frame;
  StepTimes(text, kHold);

  text.Draw(frame);

  EXPECT_EQ(ReadAlongY(frame, kFront),
            (Row{{0u, 0xFEu, 0x02u, 0x02u, 0x02u, 0u, 0u, 0u}}));
  EXPECT_EQ(ReadAlongY(frame, kBack),
            (Row{{0u, 0u, 0u, 0x80u, 0x90u, 0x90u, 0xFEu, 0u}}));
}

/*!
 * Test that 3 columns into the turn each character bends round a corner:
 * 'L' with its first column on the left at x = 1 and its second on the
 * corner the left shares with the front, 'F' with its first on the right at
 * x = 6 and its second on the corner the right shares with the back.
 */
TEST(TurningCharactersTest, BendsThePairRoundTheCorners) {
  TurningCharacters text{F("LF"), kStep};
  Frame frame;
  StepTimes(text, kHold + 2u);

  text.Draw(frame);

  EXPECT_EQ(ReadAlongY(frame, kFront),
            (Row{{0x02u, 0x02u, 0x02u, 0u, 0u, 0u, 0u, 0u}}));
  EXPECT_EQ(ReadAlongX(frame, kLeft),
            (Row{{0x02u, 0xFEu, 0u, 0u, 0u, 0u, 0u, 0u}}));
  EXPECT_EQ(ReadAlongY(frame, kBack),
            (Row{{0u, 0u, 0u, 0u, 0u, 0x80u, 0x90u, 0x90u}}));
  EXPECT_EQ(ReadAlongX(frame, kRight),
            (Row{{0u, 0u, 0u, 0u, 0u, 0u, 0xFEu, 0x90u}}));
}

/*!
 * Test that 7 columns after the hold the pair has turned a quarter: 'L'
 * stands in the middle of the left, 'F' in that of the right, each reading
 * from outside, the front and the back dark.
 */
TEST(TurningCharactersTest, StandsOnTheSidesAfterAQuarter) {
  TurningCharacters text{F("LF"), kStep};
  Frame frame;
  StepTimes(text, kHold + kQuarter - 1u);

  text.Draw(frame);

  EXPECT_EQ(ReadAlongX(frame, kLeft), kLOnTheLeft);
  EXPECT_EQ(ReadAlongX(frame, kRight), kFOnTheRight);
  EXPECT_EQ(ReadAlongY(frame, kFront), kDarkRow);
  EXPECT_EQ(ReadAlongY(frame, kBack), kDarkRow);
  EXPECT_TRUE(IsDarkInside(frame));
}

/*!
 * Test that the pair holds after a quarter for 8 steps as at the start:
 * still on the sides at the last of them, a column on at the step after.
 */
TEST(TurningCharactersTest, HoldsThePairAfterAQuarter) {
  TurningCharacters text{F("LF"), kStep};
  Frame frame;
  StepTimes(text, kHold + kQuarter - 1u + kHold - 1u);

  text.Draw(frame);
  EXPECT_EQ(ReadAlongX(frame, kLeft), kLOnTheLeft);

  text.Step();
  text.Draw(frame);
  EXPECT_EQ(ReadAlongX(frame, kLeft),
            (Row{{0u, 0u, 0u, 0x02u, 0x02u, 0x02u, 0xFEu, 0u}}));
}

/*!
 * Test that after two quarters 'F' stands on the front and 'L' on the back,
 * each reading from outside as it did on the other face.
 */
TEST(TurningCharactersTest, StandsSwappedAfterAHalf) {
  TurningCharacters text{F("LF"), kStep};
  Frame frame;
  StepTimes(text, kRound / 2u);

  text.Draw(frame);

  EXPECT_EQ(ReadAlongY(frame, kFront), kFOnTheFront);
  EXPECT_EQ(ReadAlongY(frame, kBack), kLOnTheBack);
  EXPECT_EQ(ReadAlongX(frame, kLeft), kDarkRow);
  EXPECT_EQ(ReadAlongX(frame, kRight), kDarkRow);
}

/*!
 * Test that a column before the end of the fourth quarter the pair has not
 * yet reached where it started, nor is the text done.
 */
TEST(TurningCharactersTest, TurnsThePairAFullRound) {
  TurningCharacters text{F("LF"), kStep};
  Frame frame;
  StepTimes(text, kRound - 1u);

  text.Draw(frame);

  EXPECT_EQ(ReadAlongY(frame, kFront),
            (Row{{0u, 0u, 0u, 0xFEu, 0x02u, 0x02u, 0x02u, 0u}}));
  EXPECT_FALSE(text.IsDone());
}

/*!
 * Test that at the end of the fourth quarter, where the pair started, the
 * next pair takes its place: 'A' alone, as the text has no fourth character,
 * on the front, the back dark.
 */
TEST(TurningCharactersTest, ShowsTheNextPairAfterARound) {
  TurningCharacters text{F("LFA"), kStep};
  Frame frame;
  StepTimes(text, kRound);

  text.Draw(frame);

  EXPECT_EQ(ReadAlongY(frame, kFront), kAOnTheFront);
  EXPECT_EQ(ReadAlongY(frame, kBack), kDarkRow);
  EXPECT_FALSE(text.IsDone());
}

/*!
 * Test that the next pair holds and turns as the first: a quarter after it
 * took its place, 'A' stands on the left.
 */
TEST(TurningCharactersTest, TurnsTheNextPairAsTheFirst) {
  TurningCharacters text{F("LFA"), kStep};
  Frame frame;
  StepTimes(text, kRound + kHold + kQuarter - 1u);

  text.Draw(frame);

  EXPECT_EQ(ReadAlongX(frame, kLeft),
            (Row{{0u, 0u, 0x7Eu, 0x88u, 0x88u, 0x7Eu, 0u, 0u}}));
  EXPECT_EQ(ReadAlongX(frame, kRight), kDarkRow);
}

/*!
 * Test that the text is done at the end of the last pair's round, a lit
 * frame drawn dark.
 */
TEST(TurningCharactersTest, IsDoneOnceTheLastPairHasGoneRound) {
  TurningCharacters text{F("LF"), kStep};
  Frame frame;
  frame.SetVoxels();
  StepTimes(text, kRound);

  text.Draw(frame);

  EXPECT_TRUE(text.IsDone());
  EXPECT_TRUE(IsDark(frame));
}

/*!
 * Test that a round past the one that ends it, the text neither starts again
 * nor lights a voxel.
 */
TEST(TurningCharactersTest, StaysDoneAndDarkOnceTheLastPairHasGoneRound) {
  TurningCharacters text{F("LF"), kStep};
  Frame frame;
  StepTimes(text, 2u * kRound);

  text.Draw(frame);

  EXPECT_TRUE(text.IsDone());
  EXPECT_TRUE(IsDark(frame));
}

/*!
 * Test that '!', a column wide, stands at y = 3 on the front: the 7 dark
 * columns around it do not split evenly, and the odd one lies to the right,
 * as FlyingText places it.
 */
TEST(TurningCharactersTest, CentersANarrowCharacter) {
  TurningCharacters const text{F("!"), kStep};
  Frame frame;

  text.Draw(frame);

  EXPECT_EQ(ReadAlongY(frame, kFront),
            (Row{{0u, 0u, 0u, 0xFAu, 0u, 0u, 0u, 0u}}));
}

/*!
 * Test that the euro sign, which the font has no glyph for, before 'L' is
 * skipped: 'L' and 'F' are the first pair.
 */
TEST(TurningCharactersTest, SkipsACharacterTheFontHasNoGlyphForAtTheStart) {
  TurningCharacters const text{F("\xE2\x82\xAC"
                                 "LF"),
                               kStep};
  Frame frame;

  text.Draw(frame);

  EXPECT_EQ(ReadAlongY(frame, kFront), kLOnTheFront);
  EXPECT_EQ(ReadAlongY(frame, kBack), kFOnTheBack);
}

/*!
 * Test that 0x01, which the font has no glyph for, between 'L' and 'F' is
 * skipped: 'F' is the second of the pair.
 */
TEST(TurningCharactersTest, SkipsACharacterTheFontHasNoGlyphForInAPair) {
  TurningCharacters const text{F("L\x01"
                                 "F"),
                               kStep};
  Frame frame;

  text.Draw(frame);

  EXPECT_EQ(ReadAlongY(frame, kFront), kLOnTheFront);
  EXPECT_EQ(ReadAlongY(frame, kBack), kFOnTheBack);
}

/*!
 * Test that a text that ends in the euro sign, which has no glyph, is done
 * after the round of 'L' and 'F', as if the euro sign were not there.
 */
TEST(TurningCharactersTest, IsDoneAfterTheLastCharacterWithAGlyph) {
  TurningCharacters text{F("LF\xE2\x82\xAC"), kStep};
  Frame frame;
  StepTimes(text, kRound);

  text.Draw(frame);

  EXPECT_TRUE(text.IsDone());
  EXPECT_TRUE(IsDark(frame));
}

/*!
 * Test that a text of the euro sign alone is done before its first step, a
 * lit frame drawn dark.
 */
TEST(TurningCharactersTest, IsDoneAtOnceForATextWithoutAGlyph) {
  TurningCharacters const text{F("\xE2\x82\xAC"), kStep};
  Frame frame;
  frame.SetVoxels();

  text.Draw(frame);

  EXPECT_TRUE(text.IsDone());
  EXPECT_TRUE(IsDark(frame));
}

/*!
 * Test that the empty text, which has no character to turn, is done at once.
 */
TEST(TurningCharactersTest, IsDoneAtOnceForAnEmptyText) {
  TurningCharacters const text{F(""), kStep};

  EXPECT_TRUE(text.IsDone());
}

/*!
 * Test that the time of a step, which the Player waits, is handed back as
 * given.
 */
TEST(TurningCharactersTest, StepsInTheTimeItIsGiven) {
  TurningCharacters const text{F("LF"), kStep};

  EXPECT_EQ(text.GetMillisecondsPerStep(), kStep);
}

}  // namespace
}  // namespace ledcube
