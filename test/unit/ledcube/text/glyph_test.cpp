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

/*!
 * Test that a glyph's column, whose bit 0 is its top pixel, is drawn turned
 * over, from the top layer down.
 *
 * - A pixel at each end must land at the other.
 * - A lopsided column shows the turn, where a dark, a lit and a symmetric one
 *   do not.
 */
TEST_P(DrawGlyphColumnTest, DrawsTheColumnTurnedOverFromTheTop) {
  ColumnCase const& sample{GetParam()};
  Frame frame;

  DrawGlyphColumn(frame, ColumnAt{2u, 3u}, sample.pixels);

  EXPECT_EQ(frame.GetVoxelsZ(2u, 3u), sample.layers);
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

/*!
 * Test that a column of one pixel drawn on a lit frame darkens the 7 voxels
 * off it.
 */
TEST(DrawGlyphColumnTest, DarkensTheVoxelsOfTheColumnItDoesNotLight) {
  Frame frame;
  frame.SetVoxels();

  DrawGlyphColumn(frame, ColumnAt{2u, 3u}, 0x01u);

  EXPECT_EQ(frame.GetVoxelsZ(2u, 3u), 0x80u);
}

/*!
 * Test that a dark column drawn on a lit frame leaves its neighbours along x
 * and along y lit.
 */
TEST(DrawGlyphColumnTest, LeavesTheOtherColumns) {
  Frame frame;
  frame.SetVoxels();

  DrawGlyphColumn(frame, ColumnAt{2u, 3u}, 0x00u);

  EXPECT_EQ(frame.GetVoxelsZ(3u, 3u), 0xFFu);
  EXPECT_EQ(frame.GetVoxelsZ(2u, 4u), 0xFFu);
}

/*!
 * Test that a glyph drawn across x lies in the middle of the plane at that x,
 * its first column at the left seen from the front, y = 2 for 4 columns, and
 * leaves the columns beside it, in its plane and in the next, as they were.
 */
TEST(DrawGlyphAcrossXTest, DrawsTheGlyphInTheMiddleOfThePlane) {
  Frame frame;
  frame.SetVoxels();
  SpriteGlyph const glyph{4u, {{0x7Fu, 0x40u, 0x40u, 0x40u, 0x00u}}};

  DrawGlyphAcrossX(frame, 4u, glyph);

  EXPECT_EQ(frame.GetVoxelsZ(4u, 1u), 0xFFu);
  EXPECT_EQ(frame.GetVoxelsZ(4u, 2u), 0xFEu);
  EXPECT_EQ(frame.GetVoxelsZ(4u, 3u), 0x02u);
  EXPECT_EQ(frame.GetVoxelsZ(4u, 5u), 0x02u);
  EXPECT_EQ(frame.GetVoxelsZ(4u, 6u), 0xFFu);
  EXPECT_EQ(frame.GetVoxelsZ(3u, 2u), 0xFFu);
}

/*!
 * Test that 'A' at the start of a text gives its glyph of 4 columns, whose
 * fifth is left dark, and moves the position past its one byte.
 */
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

/*!
 * Test that the a with umlaut after the 'A', 0xC3 0xA4 in UTF-8, gives its
 * glyph and moves the position past both its bytes.
 */
TEST(ReadNextGlyphTest, ReadsACharacterOfTwoBytes) {
  utl::flash_string_view const text{F("A\xC3\xA4")};
  size_t position{1u};
  SpriteGlyph glyph{};

  bool const found{ReadNextGlyph(text, &position, &glyph)};

  EXPECT_TRUE(found);
  EXPECT_EQ(position, 3u);
  EXPECT_EQ(glyph.columns, (Columns{{0x20u, 0x56u, 0x56u, 0x78u, 0x00u}}));
}

/*!
 * Test that the euro sign, valid UTF-8 the font has no glyph for, gives no
 * glyph and moves the position past its 3 bytes, so that the text reads on
 * after it.
 */
TEST(ReadNextGlyphTest, MovesPastACharacterTheFontHasNoGlyphFor) {
  utl::flash_string_view const text{F("\xE2\x82\xAC")};
  size_t position{0u};
  SpriteGlyph glyph{};

  bool const found{ReadNextGlyph(text, &position, &glyph)};

  EXPECT_FALSE(found);
  EXPECT_EQ(position, 3u);
}

/*!
 * Test that a continuation byte alone before 'A' gives no glyph and moves the
 * position on by one, so that the 'A' after it is read next.
 */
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

/*!
 * Test that a text in RAM, a utl::string_view, is read as one in flash is.
 */
TEST(ReadNextGlyphTest, ReadsACharacterOfATextInRam) {
  utl::string_view const text{"A\xC3\xA4", 3u};
  size_t position{1u};
  SpriteGlyph glyph{};

  bool const found{ReadNextGlyph(text, &position, &glyph)};

  EXPECT_TRUE(found);
  EXPECT_EQ(position, 3u);
  EXPECT_EQ(glyph.columns, (Columns{{0x20u, 0x56u, 0x56u, 0x78u, 0x00u}}));
}

/*!
 * Test that the glyph of the next character is read past the euro sign, which
 * the font has no glyph for, and a continuation byte alone, and the position
 * moved past the 'A' read.
 */
TEST(ReadGlyphOfNextCharacterTest, ReadsPastCharactersWithoutAGlyph) {
  utl::flash_string_view const text{
      F("\xE2\x82\xAC\x80"
        "AB")};
  size_t position{0u};
  SpriteGlyph glyph{};

  bool const found{ReadGlyphOfNextCharacter(text, &position, &glyph)};

  EXPECT_TRUE(found);
  EXPECT_EQ(position, 5u);
  EXPECT_EQ(glyph.columns, (Columns{{0x7Eu, 0x11u, 0x11u, 0x7Eu, 0x00u}}));
}

/*!
 * Test that a text whose rest has no character the font has a glyph for
 * gives none, the position moved to its end.
 */
TEST(ReadGlyphOfNextCharacterTest, GivesNoneAtTheEndOfTheText) {
  utl::flash_string_view const text{F("A\xE2\x82\xAC")};
  size_t position{1u};
  SpriteGlyph glyph{};

  bool const found{ReadGlyphOfNextCharacter(text, &position, &glyph)};

  EXPECT_FALSE(found);
  EXPECT_EQ(position, 4u);
}

/*!
 * Test that the empty text gives no glyph.
 */
TEST(ReadGlyphOfNextCharacterTest, GivesNoneForAnEmptyText) {
  utl::flash_string_view const text{F("")};
  size_t position{0u};
  SpriteGlyph glyph{};

  EXPECT_FALSE(ReadGlyphOfNextCharacter(text, &position, &glyph));
}

}  // namespace
}  // namespace ledcube::internal
