// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/text/glyph.h"

#include <gtest/gtest.h>
#include <stddef.h>
#include <stdint.h>
#include <utl/array.h>
#include <utl/flash_string_view.h>
#include <utl/string_view.h>

#include <ostream>
#include <string>

#include "Arduino.h"
#include "ledcube/Frame.h"
#include "ledcube/font/FontSprite5x8.h"

namespace ledcube::internal {
namespace {

// A glyph's column, bit 0 its top pixel, and the voxels it lights along z,
// bit z for the voxel at z, the top at 7.
struct ColumnCase {
  char const* name;
  uint8_t pixels;
  uint8_t layers;
};

void PrintTo(ColumnCase const& sample, std::ostream* out) {
  *out << sample.name;
}

std::string NameOfColumn(::testing::TestParamInfo<ColumnCase> const& info) {
  return info.param.name;
}

class DrawGlyphColumnTest : public ::testing::TestWithParam<ColumnCase> {};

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

TEST(DrawGlyphColumnTest, DarkensTheVoxelsOfTheColumnItDoesNotLight) {
  Frame frame;
  frame.SetVoxels();

  DrawGlyphColumn(frame, ColumnAt{2u, 3u}, 0x01u);

  EXPECT_EQ(frame.GetVoxelsZFast(2u, 3u), 0x80u);
}

TEST(DrawGlyphColumnTest, LeavesTheOtherColumns) {
  Frame frame;
  frame.SetVoxels();

  DrawGlyphColumn(frame, ColumnAt{2u, 3u}, 0x00u);

  EXPECT_EQ(frame.GetVoxelsZFast(3u, 3u), 0xFFu);
  EXPECT_EQ(frame.GetVoxelsZFast(2u, 4u), 0xFFu);
}

using Columns = utl::array<uint8_t, kSpriteColumns>;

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

TEST(ReadNextGlyphTest, ReadsACharacterOfTwoBytes) {
  utl::flash_string_view const text{F("A\xC3\xA4")};
  size_t position{1u};
  SpriteGlyph glyph{};

  bool const found{ReadNextGlyph(text, &position, &glyph)};

  EXPECT_TRUE(found);
  EXPECT_EQ(position, 3u);
  EXPECT_EQ(glyph.columns, (Columns{{0x20u, 0x56u, 0x56u, 0x78u, 0x00u}}));
}

TEST(ReadNextGlyphTest, MovesPastACharacterTheFontHasNoGlyphFor) {
  utl::flash_string_view const text{F("\xE2\x82\xAC")};
  size_t position{0u};
  SpriteGlyph glyph{};

  bool const found{ReadNextGlyph(text, &position, &glyph)};

  EXPECT_FALSE(found);
  EXPECT_EQ(position, 3u);
}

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
