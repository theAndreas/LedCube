// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/text/TextOnTrack.h"

#include <gtest/gtest.h>
#include <stdint.h>
#include <utl/flash_string_view.h>
#include <utl/string_view.h>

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

// Steps `on_track`, which runs `text`, `steps` times along kTrack.
template <typename Text>
void StepTimes(TextOnTrack& on_track, Text text, uint8_t steps) {
  for (uint8_t step{0u}; step < steps; step++) {
    on_track.Step(text, kTrack);
  }
}

TEST(TextOnTrackTest, DrawsNothingBeforeTheFirstStep) {
  utl::flash_string_view const text{F("A")};
  TextOnTrack const on_track{text};
  Frame frame;

  on_track.Draw(frame, text, kTrack);

  EXPECT_EQ(frame.GetVoxelsZFast(2u, 0u), 0u);
  EXPECT_EQ(frame.GetVoxelsZFast(2u, 2u), 0u);
  EXPECT_EQ(frame.GetVoxelsZFast(2u, 4u), 0u);
}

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

// "A" is 5 columns with its dark one: 7 steps put that one at the end of
// the track.
TEST(TextOnTrackTest, HasNotLeftWhileItsLastColumnIsOnTheTrack) {
  utl::flash_string_view const text{F("A")};
  TextOnTrack on_track{text};

  StepTimes(on_track, text, 7u);

  EXPECT_FALSE(on_track.HasLeft(kTrack));
}

TEST(TextOnTrackTest, HasLeftOnceItsLastColumnIsPastTheTrack) {
  utl::flash_string_view const text{F("A")};
  TextOnTrack on_track{text};

  StepTimes(on_track, text, 8u);

  EXPECT_TRUE(on_track.HasLeft(kTrack));
}

TEST(TextOnTrackTest, HasNotLeftWhileAnEmptyTextCrossesTheTrack) {
  utl::flash_string_view const text{F("")};
  TextOnTrack on_track{text};

  StepTimes(on_track, text, 2u);

  EXPECT_FALSE(on_track.HasLeft(kTrack));
}

TEST(TextOnTrackTest, HasLeftOnceAnEmptyTextHasCrossedTheTrack) {
  utl::flash_string_view const text{F("")};
  TextOnTrack on_track{text};

  StepTimes(on_track, text, 3u);

  EXPECT_TRUE(on_track.HasLeft(kTrack));
}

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

// A character without a glyph takes no column and runs out with the glyph
// before it: the second 'A' lies at the columns 5 to 9.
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

// "AA": the first 'A' at the columns 0 to 4, run out after step 8, the
// second at 5 to 9.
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
