// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/font/FontPc8x8.h"

#include <gtest/gtest.h>
#include <stdint.h>

#include "test/support/fixtures/unit/ledcube/font/FontPc8x8Fixture.h"

namespace ledcube {
namespace {

/*!
 * Test that each of the 256 codes of code page 437 has a glyph.
 */
TEST(FontPc8x8Test, HasAGlyphForEveryCharacterCode) {
  EXPECT_EQ(kFontPc8x8.size(), 256u);
}

/*!
 * Test that a glyph is 8 rows high, from top to bottom.
 */
TEST(FontPc8x8Test, HasEightRowsInAGlyph) {
  EXPECT_EQ(kFontPc8x8[0].size(), 8u);
}

/*!
 * Test that code 0, the start of the table, has an empty glyph.
 */
TEST(FontPc8x8Test, HoldsTheFirstGlyph) {
  EXPECT_EQ(kFontPc8x8[0x00],
            (Glyph{{0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00}}));
}

/*!
 * Test that 'A', code 0x41, an ASCII letter, has its rows at its place in code
 * page 437.
 */
TEST(FontPc8x8Test, HoldsTheRowsOfALetter) {
  EXPECT_EQ(kFontPc8x8[0x41],
            (Glyph{{0x0C, 0x1E, 0x33, 0x33, 0x3F, 0x33, 0x33, 0x00}}));
}

/*!
 * Test that 0xFE, the small square near the end of the table, has its rows:
 * 0xFF is empty as code 0 is, and would not show that the last rows are in
 * place.
 */
TEST(FontPc8x8Test, HoldsTheLastGlyphButOne) {
  EXPECT_EQ(kFontPc8x8[0xFE],
            (Glyph{{0x00, 0x00, 0x3C, 0x3C, 0x3C, 0x3C, 0x00, 0x00}}));
}

}  // namespace
}  // namespace ledcube
