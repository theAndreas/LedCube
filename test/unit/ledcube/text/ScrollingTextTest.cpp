// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/text/ScrollingText.h"

#include <gtest/gtest.h>
#include <stdint.h>
#include <utl/string_view.h>

#include "Arduino.h"
#include "ledcube/Frame.h"
#include "test/support/fixtures/unit/ledcube/text/ScrollingTextFixture.h"

namespace ledcube {
namespace {

/*!
 * Test that the text before its first step, when none of its columns has come
 * in, shows nothing.
 */
TEST(ScrollingTextTest, ShowsNothingAtTheStart) {
  ScrollingText text{F("A"), kStep};
  Frame frame;
  StepTimes(text, 0u);

  text.Draw(frame);

  EXPECT_EQ(ReadFace(frame), kDark);
}

/*!
 * Test that the first step brings the first column of 'A' in at y = 7.
 */
TEST(ScrollingTextTest, BringsInTheFirstColumnAtTheRight) {
  ScrollingText text{F("A"), kStep};
  Frame frame;
  StepTimes(text, 1u);

  text.Draw(frame);

  EXPECT_EQ(ReadFace(frame), (Face{{0u, 0u, 0u, 0u, 0u, 0u, 0u, kAOuter}}));
}

/*!
 * Test that after 4 steps the 4 lit columns of 'A' lie whole at y = 4 to 7,
 * its first leftmost.
 */
TEST(ScrollingTextTest, MovesTheTextLeftAColumnEachStep) {
  ScrollingText text{F("A"), kStep};
  Frame frame;
  StepTimes(text, 4u);

  text.Draw(frame);

  EXPECT_EQ(ReadFace(frame), kAInFull);
}

/*!
 * Test that a text in RAM runs as one in flash: after 4 steps 'A' lies whole
 * at y = 4 to 7.
 */
TEST(ScrollingTextTest, RunsATextInRam) {
  RamScrollingText text{utl::string_view{"A"}, kStep};
  Frame frame;
  StepTimes(text, 4u);

  text.Draw(frame);

  EXPECT_EQ(ReadFace(frame), kAInFull);
}

/*!
 * Test that "AA" after 6 steps has the dark column after the first 'A' at
 * y = 6, between the two.
 */
TEST(ScrollingTextTest, LeavesADarkColumnAfterEachGlyph) {
  ScrollingText text{F("AA"), kStep};
  Frame frame;
  StepTimes(text, 6u);

  text.Draw(frame);

  EXPECT_EQ(ReadFace(frame),
            (Face{{0u, 0u, kAOuter, kAInner, kAInner, kAOuter, 0u, kAOuter}}));
}

/*!
 * Test that after 11 steps the last lit column of "A", 5 columns with its dark
 * one, is at the left edge.
 */
TEST(ScrollingTextTest, RunsOutAtTheLeft) {
  ScrollingText text{F("A"), kStep};
  Frame frame;
  StepTimes(text, 11u);

  text.Draw(frame);

  EXPECT_EQ(ReadFace(frame), (Face{{kAOuter, 0u, 0u, 0u, 0u, 0u, 0u, 0u}}));
}

/*!
 * Test that after 12 steps, one short of the 13 in which "A", 5 columns,
 * crosses the 8 of the face, the text is not done.
 */
TEST(ScrollingTextTest, IsNotDoneWhileTheTextRuns) {
  ScrollingText text{F("A"), kStep};

  StepTimes(text, 12u);

  EXPECT_FALSE(text.IsDone());
}

/*!
 * Test that after the 13th step "A", 5 columns, has crossed the 8 of the face,
 * and a lit frame is drawn dark.
 */
TEST(ScrollingTextTest, IsDoneOnceTheTextHasLeft) {
  ScrollingText text{F("A"), kStep};
  Frame frame;
  frame.SetVoxels();
  StepTimes(text, 13u);

  text.Draw(frame);

  EXPECT_TRUE(text.IsDone());
  EXPECT_EQ(ReadFace(frame), kDark);
  EXPECT_TRUE(IsDarkBehindTheFace(frame));
}

/*!
 * Test that 7 steps past the 13 that end it, the text neither starts again nor
 * lights a voxel.
 */
TEST(ScrollingTextTest, StaysDoneAndDarkOnceTheTextHasLeft) {
  ScrollingText text{F("A"), kStep};
  Frame frame;
  StepTimes(text, 20u);

  text.Draw(frame);

  EXPECT_TRUE(text.IsDone());
  EXPECT_EQ(ReadFace(frame), kDark);
}

/*!
 * Test that an empty text, of no column, is done once the face's 8 steps have
 * passed.
 */
TEST(ScrollingTextTest, IsDoneOnceAnEmptyTextHasCrossedTheFace) {
  ScrollingText text{F(""), kStep};

  StepTimes(text, 8u);

  EXPECT_TRUE(text.IsDone());
}

/*!
 * Test that the time of a step, which the Player waits, is handed back as
 * given.
 */
TEST(ScrollingTextTest, StepsInTheTimeItIsGiven) {
  ScrollingText const text{F("A"), kStep};

  EXPECT_EQ(text.GetMillisecondsPerStep(), kStep);
}

/*!
 * Test that the a with umlaut, two bytes in UTF-8, is drawn whole after 4
 * steps as one glyph.
 */
TEST(ScrollingTextTest, DrawsAnUmlautWrittenInUtf8) {
  ScrollingText text{F("\xC3\xA4"), kStep};
  Frame frame;
  StepTimes(text, 4u);

  text.Draw(frame);

  EXPECT_EQ(ReadFace(frame),
            (Face{{0u, 0u, 0u, 0u, 0x04u, 0x6Au, 0x6Au, 0x1Eu}}));
}

/*!
 * Test that the euro sign before 'A', which the font has no glyph for, takes
 * no column, so that 'A' lies as it would alone.
 */
TEST(ScrollingTextTest, SkipsACharacterTheFontHasNoGlyphFor) {
  ScrollingText text{F("\xE2\x82\xAC"
                       "A"),
                     kStep};
  Frame frame;
  StepTimes(text, 4u);

  text.Draw(frame);

  EXPECT_EQ(ReadFace(frame), kAInFull);
}

/*!
 * Test that a continuation byte alone before 'A' takes no column, so that 'A'
 * lies as it would alone.
 */
TEST(ScrollingTextTest, SkipsAByteThatIsNoUtf8) {
  ScrollingText text{F("\x80"
                       "A"),
                     kStep};
  Frame frame;
  StepTimes(text, 4u);

  text.Draw(frame);

  EXPECT_EQ(ReadFace(frame), kAInFull);
}

/*!
 * Test that Draw() darkens a lit frame behind the front face too, where the
 * text never runs.
 */
TEST(ScrollingTextTest, DarkensTheFrameBehindTheFace) {
  ScrollingText text{F("A"), kStep};
  Frame frame;
  frame.SetVoxels();
  StepTimes(text, 4u);

  text.Draw(frame);

  EXPECT_EQ(ReadFace(frame), kAInFull);
  EXPECT_TRUE(IsDarkBehindTheFace(frame));
}

/*!
 * Test that a text of the euro sign alone, of no column, drawn on a lit frame
 * after 3 steps, shows nothing.
 */
TEST(ScrollingTextTest, ShowsNothingOfATextWithoutAGlyph) {
  ScrollingText text{F("\xE2\x82\xAC"), kStep};
  Frame frame;
  frame.SetVoxels();
  StepTimes(text, 3u);

  text.Draw(frame);

  EXPECT_EQ(ReadFace(frame), kDark);
  EXPECT_TRUE(IsDarkBehindTheFace(frame));
}

/*!
 * Test that "AAA" draws the same once its first 'A' has run out at step 13
 * and is no longer read at 14.
 *
 * - The three 'A' lie at the columns 0, 5 and 10, each with its dark column
 *   after it.
 * - After 14 steps, the end of the second 'A' and the third lie on the face.
 */
TEST(ScrollingTextTest, DrawsTheSameOnceItsFirstGlyphHasRunOut) {
  ScrollingText text{F("AAA"), kStep};
  Frame frame;
  StepTimes(text, 14u);

  text.Draw(frame);

  EXPECT_EQ(ReadFace(frame), (Face{{kAInner, kAInner, kAOuter, 0u, kAOuter,
                                    kAInner, kAInner, kAOuter}}));
}

/*!
 * Test that 0x01 between two 'A', a character without a glyph, takes no
 * column, and runs out with the glyph before it.
 */
TEST(ScrollingTextTest, PassesACharacterWithoutAGlyphThatHasRunOut) {
  ScrollingText text{F("A\x01"
                       "A"),
                     kStep};
  Frame frame;
  StepTimes(text, 13u);

  text.Draw(frame);

  EXPECT_EQ(ReadFace(frame),
            (Face{{kAOuter, kAInner, kAInner, kAOuter, 0u, 0u, 0u, 0u}}));
}

/*!
 * Test that an empty text drawn on a lit frame after 3 steps shows nothing.
 */
TEST(ScrollingTextTest, ShowsNothingOfAnEmptyText) {
  ScrollingText text{F(""), kStep};
  Frame frame;
  frame.SetVoxels();
  StepTimes(text, 3u);

  text.Draw(frame);

  EXPECT_EQ(ReadFace(frame), kDark);
  EXPECT_TRUE(IsDarkBehindTheFace(frame));
}

}  // namespace
}  // namespace ledcube
