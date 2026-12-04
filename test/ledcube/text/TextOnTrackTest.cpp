// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/text/TextOnTrack.h"

#include <gtest/gtest.h>
#include <stdint.h>

#include "Arduino.h"
#include "ledcube/Frame.h"
#include "ledcube/text/glyph.h"

namespace ledcube::internal {
namespace {

// A track of 3 columns at x = 2, every other one along y: index 0 at y = 0,
// 1 at y = 2, 2 at y = 4.
ColumnAt ColumnOnTrack(uint8_t index) {
  return ColumnAt{2u, static_cast<uint8_t>(index * 2u)};
}

constexpr Track kTrack{3u, &ColumnOnTrack};

// The columns of 'A' turned over, bit z for the voxel at z.
constexpr uint8_t kAOuter{0x7Eu};
constexpr uint8_t kAInner{0x88u};

// Steps `text` `steps` times along kTrack.
void StepTimes(TextOnTrack& text, uint8_t steps) {
  for (uint8_t step{0u}; step < steps; step++) {
    text.Step(kTrack);
  }
}

TEST(TextOnTrackTest, DrawsNothingBeforeTheFirstStep) {
  TextOnTrack const text{F("A")};
  Frame frame;

  text.Draw(frame, kTrack);

  EXPECT_EQ(frame.GetVoxelsZFast(2u, 0u), 0u);
  EXPECT_EQ(frame.GetVoxelsZFast(2u, 2u), 0u);
  EXPECT_EQ(frame.GetVoxelsZFast(2u, 4u), 0u);
}

TEST(TextOnTrackTest, BringsInTheFirstColumnAtTheStartOfTheTrack) {
  TextOnTrack text{F("A")};
  Frame frame;
  StepTimes(text, 1u);

  text.Draw(frame, kTrack);

  EXPECT_EQ(frame.GetVoxelsZFast(2u, 0u), kAOuter);
  EXPECT_EQ(frame.GetVoxelsZFast(2u, 2u), 0u);
  EXPECT_EQ(frame.GetVoxelsZFast(2u, 4u), 0u);
}

TEST(TextOnTrackTest, MovesTheTextOnAColumnEachStep) {
  TextOnTrack text{F("A")};
  Frame frame;
  StepTimes(text, 3u);

  text.Draw(frame, kTrack);

  EXPECT_EQ(frame.GetVoxelsZFast(2u, 0u), kAInner);
  EXPECT_EQ(frame.GetVoxelsZFast(2u, 2u), kAInner);
  EXPECT_EQ(frame.GetVoxelsZFast(2u, 4u), kAOuter);
}

TEST(TextOnTrackTest, LeavesTheVoxelsOffTheTextAsTheyAre) {
  TextOnTrack text{F("A")};
  Frame frame;
  frame.SetVoxels();
  StepTimes(text, 1u);

  text.Draw(frame, kTrack);

  EXPECT_EQ(frame.GetVoxelsZFast(2u, 0u), kAOuter);
  EXPECT_EQ(frame.GetVoxelsZFast(2u, 2u), 0xFFu);
  EXPECT_EQ(frame.GetVoxelsZFast(2u, 1u), 0xFFu);
}

// "A" is 5 columns with its dark one: 7 steps put that one at the end of
// the track.
TEST(TextOnTrackTest, HasNotLeftWhileItsLastColumnIsOnTheTrack) {
  TextOnTrack text{F("A")};

  StepTimes(text, 7u);

  EXPECT_FALSE(text.HasLeft(kTrack));
}

TEST(TextOnTrackTest, HasLeftOnceItsLastColumnIsPastTheTrack) {
  TextOnTrack text{F("A")};

  StepTimes(text, 8u);

  EXPECT_TRUE(text.HasLeft(kTrack));
}

TEST(TextOnTrackTest, HasNotLeftWhileAnEmptyTextCrossesTheTrack) {
  TextOnTrack text{F("")};

  StepTimes(text, 2u);

  EXPECT_FALSE(text.HasLeft(kTrack));
}

TEST(TextOnTrackTest, HasLeftOnceAnEmptyTextHasCrossedTheTrack) {
  TextOnTrack text{F("")};

  StepTimes(text, 3u);

  EXPECT_TRUE(text.HasLeft(kTrack));
}

TEST(TextOnTrackTest, DrawsAnUmlautWrittenInUtf8) {
  TextOnTrack text{F("\xC3\xA4")};
  Frame frame;
  StepTimes(text, 3u);

  text.Draw(frame, kTrack);

  EXPECT_EQ(frame.GetVoxelsZFast(2u, 0u), 0x6Au);
  EXPECT_EQ(frame.GetVoxelsZFast(2u, 2u), 0x6Au);
  EXPECT_EQ(frame.GetVoxelsZFast(2u, 4u), 0x04u);
}

TEST(TextOnTrackTest, SkipsACharacterTheFontHasNoGlyphFor) {
  TextOnTrack text{
      F("\xE2\x82\xAC"
        "A")};
  Frame frame;
  StepTimes(text, 3u);

  text.Draw(frame, kTrack);

  EXPECT_EQ(frame.GetVoxelsZFast(2u, 0u), kAInner);
  EXPECT_EQ(frame.GetVoxelsZFast(2u, 2u), kAInner);
  EXPECT_EQ(frame.GetVoxelsZFast(2u, 4u), kAOuter);
}

TEST(TextOnTrackTest, SkipsAByteThatIsNoUtf8) {
  TextOnTrack text{
      F("\x80"
        "A")};
  Frame frame;
  StepTimes(text, 3u);

  text.Draw(frame, kTrack);

  EXPECT_EQ(frame.GetVoxelsZFast(2u, 0u), kAInner);
  EXPECT_EQ(frame.GetVoxelsZFast(2u, 2u), kAInner);
  EXPECT_EQ(frame.GetVoxelsZFast(2u, 4u), kAOuter);
}

// A character without a glyph takes no column and runs out with the glyph
// before it: the second 'A' lies at the columns 5 to 9.
TEST(TextOnTrackTest, PassesACharacterWithoutAGlyphThatHasRunOut) {
  TextOnTrack text{
      F("A\x01"
        "A")};
  Frame frame;
  StepTimes(text, 9u);

  text.Draw(frame, kTrack);

  EXPECT_EQ(frame.GetVoxelsZFast(2u, 0u), kAOuter);
  EXPECT_EQ(frame.GetVoxelsZFast(2u, 2u), kAInner);
  EXPECT_EQ(frame.GetVoxelsZFast(2u, 4u), kAInner);
}

// "AA": the first 'A' at the columns 0 to 4, run out after step 8, the
// second at 5 to 9.
TEST(TextOnTrackTest, DrawsTheGlyphAfterOneThatHasRunOut) {
  TextOnTrack text{F("AA")};
  Frame frame;
  StepTimes(text, 9u);

  text.Draw(frame, kTrack);

  EXPECT_EQ(frame.GetVoxelsZFast(2u, 0u), kAOuter);
  EXPECT_EQ(frame.GetVoxelsZFast(2u, 2u), kAInner);
  EXPECT_EQ(frame.GetVoxelsZFast(2u, 4u), kAInner);
}

}  // namespace
}  // namespace ledcube::internal
