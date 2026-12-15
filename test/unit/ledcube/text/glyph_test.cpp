// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/text/glyph.h"

#include <gtest/gtest.h>
#include <stddef.h>
#include <stdint.h>
#include <utl/flash_string_view.h>
#include <utl/string_view.h>

#include "Arduino.h"
#include "ledcube/Frame.h"
#include "ledcube/font/FontSprite5x8.h"
#include "test/support/fixtures/unit/ledcube/text/glyph_fixture.h"

namespace ledcube::internal {
namespace {

/*
 * Tests a pixel at each end, which must land at the other, and a lopsided
 * column, which shows the turn where a dark, a lit and a symmetric one do not.
 */
TEST_P(DrawGlyphColumnTest, DrawsTheColumnTurnedOverFromTheTop) {
  ColumnCase const& sample{GetParam()};
  Frame frame;

  DrawGlyphColumn(frame, ColumnAt{2u, 3u}, sample.pixels);

  EXPECT_EQ(frame.GetVoxelsZFast(2u, 3u), sample.layers);
}

INSTANTIATE_TEST_SUITE_P(
    Columns, DrawGlyphColumnTest,
    ::testing::Values(ColumnCase{"Dark", 0x00u, 0x00u},
                      ColumnCase{"TheTopPixel", 0x01u, 0x80u},
                      ColumnCase{"TheBottomPixel", 0x80u, 0x01u},
                      ColumnCase{"ColumnOfA", 0x11u, 0x88u},
                      ColumnCase{"Symmetric", 0x7Eu, 0x7Eu},
                      ColumnCase{"Lopsided", 0x5Fu, 0xFAu},
                      ColumnCase{"Lit", 0xFFu, 0xFFu}),
    NameOfColumn);

// Tests a column of one pixel drawn on a lit frame: the 7 voxels off it go
// dark.
TEST(DrawGlyphColumnTest, DarkensTheVoxelsOfTheColumnItDoesNotLight) {
  Frame frame;
  frame.SetVoxels();

  DrawGlyphColumn(frame, ColumnAt{2u, 3u}, 0x01u);

  EXPECT_EQ(frame.GetVoxelsZFast(2u, 3u), 0x80u);
}

// Tests a dark column drawn on a lit frame: its neighbours along x and along
// y stay lit.
TEST(DrawGlyphColumnTest, LeavesTheOtherColumns) {
  Frame frame;
  frame.SetVoxels();

  DrawGlyphColumn(frame, ColumnAt{2u, 3u}, 0x00u);

  EXPECT_EQ(frame.GetVoxelsZFast(3u, 3u), 0xFFu);
  EXPECT_EQ(frame.GetVoxelsZFast(2u, 4u), 0xFFu);
}

// Tests 'A' of 4 columns, whose fifth is left dark, at the start of a text:
// the position moves past its one byte.
TEST(ReadNextGlyphTest, ReadsTheGlyphOfTheCharacterAndMovesPastIt) {
  utl::flash_string_view const text{F("A\xC3\xA4")};
  size_t position{0u};
  SpriteGlyph glyph{};

  bool const found{ReadNextGlyph(text, &position, &glyph)};

  EXPECT_TRUE(found);
  EXPECT_EQ(position, 1u);
  EXPECT_EQ(glyph.width, 4u);
  EXPECT_EQ(glyph.columns, (Columns{{0x7Eu, 0x11u, 0x11u, 0x7Eu, 0x00u}}));
}

// Tests the a with umlaut after the 'A', 0xC3 0xA4 in UTF-8: the position
// moves past both its bytes.
TEST(ReadNextGlyphTest, ReadsACharacterOfTwoBytes) {
  utl::flash_string_view const text{F("A\xC3\xA4")};
  size_t position{1u};
  SpriteGlyph glyph{};

  bool const found{ReadNextGlyph(text, &position, &glyph)};

  EXPECT_TRUE(found);
  EXPECT_EQ(position, 3u);
  EXPECT_EQ(glyph.columns, (Columns{{0x20u, 0x56u, 0x56u, 0x78u, 0x00u}}));
}

// Tests the euro sign, valid UTF-8 the font has no glyph for: the position
// moves past its 3 bytes, so that the text reads on after it.
TEST(ReadNextGlyphTest, MovesPastACharacterTheFontHasNoGlyphFor) {
  utl::flash_string_view const text{F("\xE2\x82\xAC")};
  size_t position{0u};
  SpriteGlyph glyph{};

  bool const found{ReadNextGlyph(text, &position, &glyph)};

  EXPECT_FALSE(found);
  EXPECT_EQ(position, 3u);
}

// Tests a continuation byte alone before 'A': the position moves on by one,
// so that the 'A' after it is read next.
TEST(ReadNextGlyphTest, MovesPastAByteThatIsNoUtf8ByOne) {
  utl::flash_string_view const text{
      F("\x80"
        "A")};
  size_t position{0u};
  SpriteGlyph glyph{};

  bool const found{ReadNextGlyph(text, &position, &glyph)};

  EXPECT_FALSE(found);
  EXPECT_EQ(position, 1u);
}

// Tests a text in RAM, a utl::string_view, read as one in flash is.
TEST(ReadNextGlyphTest, ReadsACharacterOfATextInRam) {
  utl::string_view const text{"A\xC3\xA4", 3u};
  size_t position{1u};
  SpriteGlyph glyph{};

  bool const found{ReadNextGlyph(text, &position, &glyph)};

  EXPECT_TRUE(found);
  EXPECT_EQ(position, 3u);
  EXPECT_EQ(glyph.columns, (Columns{{0x20u, 0x56u, 0x56u, 0x78u, 0x00u}}));
}

}  // namespace
}  // namespace ledcube::internal
