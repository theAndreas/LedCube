// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/text/FlyingText.h"

#include <gtest/gtest.h>
#include <utl/string_view.h>

#include "Arduino.h"
#include "ledcube/Frame.h"
#include "test/support/fixtures/unit/ledcube/text/FlyingTextFixture.h"

namespace ledcube {
namespace {

/*!
 * Test that the text before its first step shows its first character in the
 * middle of the back plane, x = 7, the rest dark.
 */
TEST(FlyingTextTest, ShowsItsFirstCharacterAtTheBack) {
  FlyingText const text{F("A"), kStep};
  Frame frame;

  text.Draw(frame);

  EXPECT_EQ(ReadPlane(frame, kBack), kA);
  EXPECT_TRUE(IsDarkBesides(frame, kBack));
}

/*!
 * Test that 3 steps bring the character from x = 7 to x = 4, the planes it
 * left dark.
 */
TEST(FlyingTextTest, FliesAPlaneForwardEachStep) {
  FlyingText text{F("A"), kStep};
  Frame frame;
  StepTimes(text, 3u);

  text.Draw(frame);

  EXPECT_EQ(ReadPlane(frame, 4u), kA);
  EXPECT_TRUE(IsDarkBesides(frame, 4u));
}

/*!
 * Test that the 7th step brings the character to the front, x = 0: a step for
 * each plane from the back.
 */
TEST(FlyingTextTest, ReachesTheFrontAfterSevenSteps) {
  FlyingText text{F("A"), kStep};
  Frame frame;
  StepTimes(text, 7u);

  text.Draw(frame);

  EXPECT_EQ(ReadPlane(frame, kFront), kA);
  EXPECT_TRUE(IsDarkBesides(frame, kFront));
}

/*!
 * Test that at step 14, the last of the 8 that a character holds at the front
 * from step 7, it is still there, and the text not done.
 */
TEST(FlyingTextTest, HoldsACharacterAtTheFrontForEightSteps) {
  FlyingText text{F("A"), kStep};
  Frame frame;
  StepTimes(text, 14u);

  text.Draw(frame);

  EXPECT_EQ(ReadPlane(frame, kFront), kA);
  EXPECT_FALSE(text.IsDone());
}

/*!
 * Test that at step 15, after the hold of 'A', the degree sign, two bytes in
 * UTF-8, appears at the back, and 'A' is gone.
 */
TEST(FlyingTextTest, BringsTheNextCharacterAtTheBackAfterTheHold) {
  FlyingText text{F("A\xC2\xB0"), kStep};
  Frame frame;
  StepTimes(text, 15u);

  text.Draw(frame);

  EXPECT_EQ(ReadPlane(frame, kBack), kDegree);
  EXPECT_TRUE(IsDarkBesides(frame, kBack));
}

/*!
 * Test that the degree sign 7 steps after it appeared lies at the front, as
 * 'A' did after its 7.
 */
TEST(FlyingTextTest, FliesTheNextCharacterAsTheFirst) {
  FlyingText text{F("A\xC2\xB0"), kStep};
  Frame frame;
  StepTimes(text, 15u + 7u);

  text.Draw(frame);

  EXPECT_EQ(ReadPlane(frame, kFront), kDegree);
  EXPECT_FALSE(text.IsDone());
}

/*!
 * Test that a text in RAM flies as one in flash: after the hold of 'A' and 7
 * steps, the degree sign, two bytes of UTF-8, has reached the front.
 */
TEST(FlyingTextTest, FliesATextInRam) {
  RamFlyingText text{utl::string_view{"A\xC2\xB0"}, kStep};
  Frame frame;
  StepTimes(text, 15u + 7u);

  text.Draw(frame);

  EXPECT_EQ(ReadPlane(frame, kFront), kDegree);
  EXPECT_FALSE(text.IsDone());
}

/*!
 * Test that a text of one character is done at step 15, after its hold, and a
 * lit frame is drawn dark.
 */
TEST(FlyingTextTest, IsDoneOnceTheLastCharacterHasHeld) {
  FlyingText text{F("A"), kStep};
  Frame frame;
  frame.SetVoxels();
  StepTimes(text, 15u);

  text.Draw(frame);

  EXPECT_TRUE(text.IsDone());
  EXPECT_EQ(ReadPlane(frame, kFront), kDark);
  EXPECT_TRUE(IsDarkBesides(frame, kFront));
}

/*!
 * Test that 15 steps past the 15 that end it, the text neither starts again
 * nor lights a voxel.
 */
TEST(FlyingTextTest, StaysDoneAndDarkOnceTheLastCharacterHasHeld) {
  FlyingText text{F("A"), kStep};
  Frame frame;
  StepTimes(text, 30u);

  text.Draw(frame);

  EXPECT_TRUE(text.IsDone());
  EXPECT_EQ(ReadPlane(frame, kFront), kDark);
  EXPECT_TRUE(IsDarkBesides(frame, kFront));
}

/*!
 * Test that a character in flight, 3 steps after the start, long before its
 * hold ends, leaves the text not done.
 */
TEST(FlyingTextTest, IsNotDoneWhileACharacterFlies) {
  FlyingText text{F("A"), kStep};

  StepTimes(text, 3u);

  EXPECT_FALSE(text.IsDone());
}

/*!
 * Test that '!', a column wide, 0x5F, lies at y = 3: the 7 dark columns around
 * it do not split evenly, and the odd one lies to the right.
 */
TEST(FlyingTextTest, CentersANarrowCharacter) {
  FlyingText const text{F("!"), kStep};
  Frame frame;

  text.Draw(frame);

  EXPECT_EQ(ReadPlane(frame, kBack),
            (PlaneColumns{{0u, 0u, 0u, 0xFAu, 0u, 0u, 0u, 0u}}));
}

/*!
 * Test that ',', two columns wide, lies at y = 3 and 4: three columns to the
 * left, three to the right.
 */
TEST(FlyingTextTest, CentersACharacterTwoColumnsWide) {
  FlyingText const text{F(","), kStep};
  Frame frame;

  text.Draw(frame);

  EXPECT_EQ(ReadPlane(frame, kBack),
            (PlaneColumns{{0u, 0u, 0u, 0x0Du, 0x0Eu, 0u, 0u, 0u}}));
}

/*!
 * Test that '#', five columns wide, lies at y = 1 to 5: a column nearer the
 * left than the right, as the middle lies between two columns.
 */
TEST(FlyingTextTest, CentersACharacterFiveColumnsWideAColumnToTheLeft) {
  FlyingText const text{F("#"), kStep};
  Frame frame;

  text.Draw(frame);

  EXPECT_EQ(ReadPlane(frame, kBack),
            (PlaneColumns{{0u, 0x28u, 0x7Cu, 0x28u, 0x7Cu, 0x28u, 0u, 0u}}));
}

/*!
 * Test that Draw() darkens a lit frame but for the character at the back.
 */
TEST(FlyingTextTest, DarkensTheFrameBesidesTheCharacter) {
  FlyingText const text{F("A"), kStep};
  Frame frame;
  frame.SetVoxels();

  text.Draw(frame);

  EXPECT_EQ(ReadPlane(frame, kBack), kA);
  EXPECT_TRUE(IsDarkBesides(frame, kBack));
}

/*!
 * Test that the euro sign, which the font has no glyph for, before 'A' is
 * skipped: 'A' is the first to appear.
 */
TEST(FlyingTextTest, SkipsACharacterTheFontHasNoGlyphForAtTheStart) {
  FlyingText const text{F("\xE2\x82\xAC"
                          "A"),
                        kStep};
  Frame frame;

  text.Draw(frame);

  EXPECT_EQ(ReadPlane(frame, kBack), kA);
}

/*!
 * Test that 0x01, which the font has no glyph for, between 'A' and the degree
 * sign is skipped: after the hold of 'A' the degree sign appears.
 */
TEST(FlyingTextTest, SkipsACharacterTheFontHasNoGlyphForInBetween) {
  FlyingText text{F("A\x01\xC2\xB0"), kStep};
  Frame frame;
  StepTimes(text, 15u);

  text.Draw(frame);

  EXPECT_EQ(ReadPlane(frame, kBack), kDegree);
}

/*!
 * Test that a text that ends in the euro sign, which has no glyph, is done
 * after the hold of 'A', as if the euro sign were not there.
 */
TEST(FlyingTextTest, IsDoneAfterTheLastCharacterWithAGlyph) {
  FlyingText text{F("A\xE2\x82\xAC"), kStep};
  Frame frame;
  StepTimes(text, 15u);

  text.Draw(frame);

  EXPECT_TRUE(text.IsDone());
  EXPECT_TRUE(IsDarkBesides(frame, kFront));
  EXPECT_EQ(ReadPlane(frame, kFront), kDark);
}

/*!
 * Test that a continuation byte alone before 'A' is skipped: 'A' is the first
 * to appear.
 */
TEST(FlyingTextTest, SkipsAByteThatIsNoUtf8) {
  FlyingText const text{F("\x80"
                          "A"),
                        kStep};
  Frame frame;

  text.Draw(frame);

  EXPECT_EQ(ReadPlane(frame, kBack), kA);
}

/*!
 * Test that a text of the euro sign alone is done before its first step, a
 * lit frame drawn dark.
 */
TEST(FlyingTextTest, IsDoneAtOnceForATextWithoutAGlyph) {
  FlyingText const text{F("\xE2\x82\xAC"), kStep};
  Frame frame;
  frame.SetVoxels();

  text.Draw(frame);

  EXPECT_TRUE(text.IsDone());
  EXPECT_TRUE(IsDarkBesides(frame, kFront));
  EXPECT_EQ(ReadPlane(frame, kFront), kDark);
}

/*!
 * Test that the empty text, which has no character to fly, is done at once.
 */
TEST(FlyingTextTest, IsDoneAtOnceForAnEmptyText) {
  FlyingText const text{F(""), kStep};

  EXPECT_TRUE(text.IsDone());
}

/*!
 * Test that the time of a step, which the Player waits, is handed back as
 * given.
 */
TEST(FlyingTextTest, StepsInTheTimeItIsGiven) {
  FlyingText const text{F("A"), kStep};

  EXPECT_EQ(text.GetMillisecondsPerStep(), kStep);
}

}  // namespace
}  // namespace ledcube
