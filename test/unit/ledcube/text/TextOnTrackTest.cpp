// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/text/TextOnTrack.h"

#include <gtest/gtest.h>
#include <utl/flash_string_view.h>
#include <utl/string_view.h>

#include "Arduino.h"
#include "ledcube/Frame.h"
#include "test/support/fixtures/unit/ledcube/text/TextOnTrackFixture.h"

namespace ledcube::internal {
namespace {

// Tests a text before its first step, when none of its columns lies on the
// track yet.
TEST(TextOnTrackTest, DrawsNothingBeforeTheFirstStep) {
  utl::flash_string_view const text{F("A")};
  TextOnTrack const on_track{text};
  Frame frame;

  on_track.Draw(frame, text, kTrack);

  EXPECT_EQ(frame.GetVoxelsZFast(2u, 0u), 0u);
  EXPECT_EQ(frame.GetVoxelsZFast(2u, 2u), 0u);
  EXPECT_EQ(frame.GetVoxelsZFast(2u, 4u), 0u);
}

// Tests the first step, which puts the first column of 'A' at index 0, y = 0.
TEST(TextOnTrackTest, BringsInTheFirstColumnAtTheStartOfTheTrack) {
  utl::flash_string_view const text{F("A")};
  TextOnTrack on_track{text};
  Frame frame;
  StepTimes(on_track, text, 1u);

  on_track.Draw(frame, text, kTrack);

  EXPECT_EQ(frame.GetVoxelsZFast(2u, 0u), kAOuter);
  EXPECT_EQ(frame.GetVoxelsZFast(2u, 2u), 0u);
  EXPECT_EQ(frame.GetVoxelsZFast(2u, 4u), 0u);
}

// Tests 3 steps, after which the first column of 'A' lies at the track's end,
// y = 4, and the two after it behind.
TEST(TextOnTrackTest, MovesTheTextOnAColumnEachStep) {
  utl::flash_string_view const text{F("A")};
  TextOnTrack on_track{text};
  Frame frame;
  StepTimes(on_track, text, 3u);

  on_track.Draw(frame, text, kTrack);

  EXPECT_EQ(frame.GetVoxelsZFast(2u, 0u), kAInner);
  EXPECT_EQ(frame.GetVoxelsZFast(2u, 2u), kAInner);
  EXPECT_EQ(frame.GetVoxelsZFast(2u, 4u), kAOuter);
}

/*
 * Tests a lit frame after the first step: a voxel off the track, y = 1, and
 * one of the track the text has not reached, y = 2, stay lit, for the caller
 * to darken.
 */
TEST(TextOnTrackTest, LeavesTheVoxelsOffTheTextAsTheyAre) {
  utl::flash_string_view const text{F("A")};
  TextOnTrack on_track{text};
  Frame frame;
  frame.SetVoxels();
  StepTimes(on_track, text, 1u);

  on_track.Draw(frame, text, kTrack);

  EXPECT_EQ(frame.GetVoxelsZFast(2u, 0u), kAOuter);
  EXPECT_EQ(frame.GetVoxelsZFast(2u, 2u), 0xFFu);
  EXPECT_EQ(frame.GetVoxelsZFast(2u, 1u), 0xFFu);
}

// Tests 7 steps: "A" is 5 columns with its dark one, and 7 steps put that
// one at the end of the track.
TEST(TextOnTrackTest, HasNotLeftWhileItsLastColumnIsOnTheTrack) {
  utl::flash_string_view const text{F("A")};
  TextOnTrack on_track{text};

  StepTimes(on_track, text, 7u);

  EXPECT_FALSE(on_track.HasLeft(kTrack));
}

// Tests the 8th step, which moves the dark column of "A" past the end of the
// track.
TEST(TextOnTrackTest, HasLeftOnceItsLastColumnIsPastTheTrack) {
  utl::flash_string_view const text{F("A")};
  TextOnTrack on_track{text};

  StepTimes(on_track, text, 8u);

  EXPECT_TRUE(on_track.HasLeft(kTrack));
}

// Tests an empty text, of no column, which still takes the track's 3 steps
// to cross it: 2 are one short.
TEST(TextOnTrackTest, HasNotLeftWhileAnEmptyTextCrossesTheTrack) {
  utl::flash_string_view const text{F("")};
  TextOnTrack on_track{text};

  StepTimes(on_track, text, 2u);

  EXPECT_FALSE(on_track.HasLeft(kTrack));
}

// Tests an empty text after the track's 3 steps, the fewest a text takes.
TEST(TextOnTrackTest, HasLeftOnceAnEmptyTextHasCrossedTheTrack) {
  utl::flash_string_view const text{F("")};
  TextOnTrack on_track{text};

  StepTimes(on_track, text, 3u);

  EXPECT_TRUE(on_track.HasLeft(kTrack));
}

// Tests the a with umlaut, two bytes in UTF-8 read as one glyph: after 3
// steps its first 3 columns lie on the track.
TEST(TextOnTrackTest, DrawsAnUmlautWrittenInUtf8) {
  utl::flash_string_view const text{F("\xC3\xA4")};
  TextOnTrack on_track{text};
  Frame frame;
  StepTimes(on_track, text, 3u);

  on_track.Draw(frame, text, kTrack);

  EXPECT_EQ(frame.GetVoxelsZFast(2u, 0u), 0x6Au);
  EXPECT_EQ(frame.GetVoxelsZFast(2u, 2u), 0x6Au);
  EXPECT_EQ(frame.GetVoxelsZFast(2u, 4u), 0x04u);
}

// Tests the euro sign before 'A', which the font has no glyph for and which
// takes no column: 'A' lies as it would alone.
TEST(TextOnTrackTest, SkipsACharacterTheFontHasNoGlyphFor) {
  utl::flash_string_view const text{
      F("\xE2\x82\xAC"
        "A")};
  TextOnTrack on_track{text};
  Frame frame;
  StepTimes(on_track, text, 3u);

  on_track.Draw(frame, text, kTrack);

  EXPECT_EQ(frame.GetVoxelsZFast(2u, 0u), kAInner);
  EXPECT_EQ(frame.GetVoxelsZFast(2u, 2u), kAInner);
  EXPECT_EQ(frame.GetVoxelsZFast(2u, 4u), kAOuter);
}

// Tests a continuation byte alone before 'A', which takes no column: 'A'
// lies as it would alone.
TEST(TextOnTrackTest, SkipsAByteThatIsNoUtf8) {
  utl::flash_string_view const text{
      F("\x80"
        "A")};
  TextOnTrack on_track{text};
  Frame frame;
  StepTimes(on_track, text, 3u);

  on_track.Draw(frame, text, kTrack);

  EXPECT_EQ(frame.GetVoxelsZFast(2u, 0u), kAInner);
  EXPECT_EQ(frame.GetVoxelsZFast(2u, 2u), kAInner);
  EXPECT_EQ(frame.GetVoxelsZFast(2u, 4u), kAOuter);
}

/*
 * Tests 0x01 between two 'A': a character without a glyph takes no column
 * and runs out with the glyph before it, so that after 9 steps the second 'A'
 * lies at the text's columns 5 to 9.
 */
TEST(TextOnTrackTest, PassesACharacterWithoutAGlyphThatHasRunOut) {
  utl::flash_string_view const text{
      F("A\x01"
        "A")};
  TextOnTrack on_track{text};
  Frame frame;
  StepTimes(on_track, text, 9u);

  on_track.Draw(frame, text, kTrack);

  EXPECT_EQ(frame.GetVoxelsZFast(2u, 0u), kAOuter);
  EXPECT_EQ(frame.GetVoxelsZFast(2u, 2u), kAInner);
  EXPECT_EQ(frame.GetVoxelsZFast(2u, 4u), kAInner);
}

/*
 * Tests "AA" after 9 steps: the first 'A', at the text's columns 0 to 4, has
 * run out after step 8, and the second, at 5 to 9, is drawn where it lies.
 */
TEST(TextOnTrackTest, DrawsTheGlyphAfterOneThatHasRunOut) {
  utl::flash_string_view const text{F("AA")};
  TextOnTrack on_track{text};
  Frame frame;
  StepTimes(on_track, text, 9u);

  on_track.Draw(frame, text, kTrack);

  EXPECT_EQ(frame.GetVoxelsZFast(2u, 0u), kAOuter);
  EXPECT_EQ(frame.GetVoxelsZFast(2u, 2u), kAInner);
  EXPECT_EQ(frame.GetVoxelsZFast(2u, 4u), kAInner);
}

// Tests a text in RAM, a utl::string_view, which runs as one in flash does.
TEST(TextOnTrackTest, RunsATextInRam) {
  utl::string_view const text{"A", 1u};
  TextOnTrack on_track{text};
  Frame frame;
  StepTimes(on_track, text, 3u);

  on_track.Draw(frame, text, kTrack);

  EXPECT_EQ(frame.GetVoxelsZFast(2u, 0u), kAInner);
  EXPECT_EQ(frame.GetVoxelsZFast(2u, 2u), kAInner);
  EXPECT_EQ(frame.GetVoxelsZFast(2u, 4u), kAOuter);
}

}  // namespace
}  // namespace ledcube::internal
