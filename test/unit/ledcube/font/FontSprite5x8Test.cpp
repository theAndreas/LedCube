// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/font/FontSprite5x8.h"

#include <Utl.h>
#include <gtest/gtest.h>
#include <utl/status.h>

#include "ledcube/Error.h"
#include "test/support/fixtures/unit/ledcube/font/FontSprite5x8Fixture.h"

namespace ledcube {
namespace {

/*!
 * Test that the table holds 103 glyphs: the 96 ASCII characters from the space
 * to DEL, the six umlauts and the degree sign.
 */
TEST(FontSprite5x8Test, HoldsAGlyphForEachCharacterItHas) {
  EXPECT_EQ(kFontSprite5x8.size(), 103u);
}

/*!
 * Test that ReadGlyph() reads the width and the columns of the first and the
 * last glyph of ASCII, a letter, and each glyph beyond ASCII, whose code point
 * is not its place in the table.
 */
TEST_P(ReadGlyphTest, ReadsTheGlyphOfTheCodePoint) {
  GlyphCase const& sample{GetParam()};
  SpriteGlyph glyph{};

  utl::Status const error{ReadGlyph(sample.code_point, &glyph)};

  EXPECT_EQ(error, utl::Status::Ok());
  EXPECT_EQ(glyph.width, sample.width);
  EXPECT_EQ(glyph.columns, sample.columns);
}

INSTANTIATE_TEST_SUITE_P(
    CodePoints, ReadGlyphTest,
    ::testing::Values(
        GlyphCase{"TheSpaceFirst", 0x20, 3, {{0x00, 0x00, 0x00, 0x00, 0x00}}},
        GlyphCase{"ALetter", 'A', 4, {{0x7E, 0x11, 0x11, 0x7E, 0x00}}},
        GlyphCase{"TheTilde", '~', 4, {{0x08, 0x04, 0x08, 0x04, 0x00}}},
        GlyphCase{"TheLastAscii", 0x7F, 4, {{0x7F, 0x41, 0x41, 0x7F, 0x00}}},
        GlyphCase{"TheDegreeSign", 0xB0, 3, {{0x02, 0x05, 0x02, 0x00, 0x00}}},
        GlyphCase{"CapitalAe", 0xC4, 4, {{0x7C, 0x13, 0x13, 0x7C, 0x00}}},
        GlyphCase{"CapitalOe", 0xD6, 4, {{0x3C, 0x43, 0x43, 0x3C, 0x00}}},
        GlyphCase{"CapitalUe", 0xDC, 4, {{0x3E, 0x41, 0x41, 0x3E, 0x00}}},
        GlyphCase{"SmallAe", 0xE4, 4, {{0x20, 0x56, 0x56, 0x78, 0x00}}},
        GlyphCase{"SmallOe", 0xF6, 4, {{0x38, 0x46, 0x46, 0x38, 0x00}}},
        GlyphCase{"SmallUe", 0xFC, 4, {{0x3C, 0x42, 0x42, 0x7C, 0x00}}}),
    NameOfGlyph);

/*!
 * Test that a code point the font has no glyph for gives kOutOfRange and leaves
 * the glyph read into as it was.
 *
 * - The code points lie on both sides of each range the font has, one beyond
 *   Latin-1 whose low byte is that of a glyph, and the largest.
 * - The glyph read into holds what no glyph of the font holds, so that a write
 *   to it shows.
 */
TEST_P(ReadGlyphMissingTest, ReturnsOutOfRangeAndLeavesTheGlyph) {
  MissingCase const& sample{GetParam()};
  SpriteGlyph glyph{2, {{0x01, 0x02, 0x03, 0x04, 0x05}}};

  utl::Status const error{ReadGlyph(sample.code_point, &glyph)};

  EXPECT_EQ(error, Error::kOutOfRange);
  EXPECT_EQ(glyph.width, 2u);
  EXPECT_EQ(glyph.columns, (Columns{{0x01, 0x02, 0x03, 0x04, 0x05}}));
}

INSTANTIATE_TEST_SUITE_P(
    CodePoints, ReadGlyphMissingTest,
    ::testing::Values(MissingCase{"TheFirst", 0x00},
                      MissingCase{"OneBeforeTheSpace", 0x1F},
                      MissingCase{"OneBeyondTheLastAscii", 0x80},
                      MissingCase{"OneBeforeTheDegreeSign", 0xAF},
                      MissingCase{"OneBeyondTheDegreeSign", 0xB1},
                      MissingCase{"OneBeforeCapitalAe", 0xC3},
                      MissingCase{"OneBeyondSmallUe", 0xFD},
                      MissingCase{"TheLastOfLatin1", 0xFF},
                      MissingCase{"TheFirstBeyondLatin1", 0x100},
                      MissingCase{"CapitalAeAWholeByteHigher", 0x1C4},
                      MissingCase{"AboveSixteenBits", 0x10041},
                      MissingCase{"TheLargest", 0xFFFFFFFFu}),
    NameOfMissing);

}  // namespace
}  // namespace ledcube
