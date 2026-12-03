// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/font/FontSprite5x8.h"

#include <gtest/gtest.h>
#include <stdint.h>
#include <utl/array.h>

#include <ostream>
#include <string>

#include "ledcube/Error.h"

namespace ledcube {
namespace {

using Columns = utl::array<uint8_t, 5>;

// A glyph is its width and its columns, 6 bytes of flash, and the table holds
// the ASCII characters from the space, the umlauts and the degree sign.
static_assert(sizeof(SpriteGlyph) == 6);

TEST(FontSprite5x8Test, HoldsAGlyphForEachCharacterItHas) {
  EXPECT_EQ(kFontSprite5x8.size(), 103u);
}

// A code point and the glyph the font has for it.
struct GlyphCase {
  char const* name;
  uint32_t code_point;
  uint8_t width;
  Columns columns;
};

// The case's name, which ctest shows: GoogleTest would print the struct's
// bytes, its pointer to the name among them, which differ from run to run.
void PrintTo(GlyphCase const& sample, std::ostream* out) {
  *out << sample.name;
}

std::string NameOfGlyph(::testing::TestParamInfo<GlyphCase> const& info) {
  return info.param.name;
}

class ReadGlyphTest : public ::testing::TestWithParam<GlyphCase> {};

TEST_P(ReadGlyphTest, ReadsTheGlyphOfTheCodePoint) {
  GlyphCase const& sample{GetParam()};
  SpriteGlyph glyph{};

  Error const error{ReadGlyph(sample.code_point, &glyph)};

  EXPECT_EQ(error, Error::kNone);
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

// A code point the font has no glyph for.
struct MissingCase {
  char const* name;
  uint32_t code_point;
};

void PrintTo(MissingCase const& sample, std::ostream* out) {
  *out << sample.name;
}

std::string NameOfMissing(::testing::TestParamInfo<MissingCase> const& info) {
  return info.param.name;
}

class ReadGlyphMissingTest : public ::testing::TestWithParam<MissingCase> {};

TEST_P(ReadGlyphMissingTest, ReturnsOutOfRangeAndLeavesTheGlyph) {
  MissingCase const& sample{GetParam()};
  SpriteGlyph glyph{2, {{0x01, 0x02, 0x03, 0x04, 0x05}}};

  Error const error{ReadGlyph(sample.code_point, &glyph)};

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
