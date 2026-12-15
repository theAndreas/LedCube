// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/font/FontPc8x8.h"

#include <gtest/gtest.h>
#include <stdint.h>
#include <utl/array.h>

namespace ledcube {
namespace {

using Glyph = utl::array<uint8_t, 8>;

TEST(FontPc8x8Test, HasAGlyphForEveryCharacterCode) {
  EXPECT_EQ(kFontPc8x8.size(), 256u);
}

TEST(FontPc8x8Test, HasEightRowsInAGlyph) {
  EXPECT_EQ(kFontPc8x8[0].size(), 8u);
}

TEST(FontPc8x8Test, HoldsTheFirstGlyph) {
  EXPECT_EQ(kFontPc8x8[0x00],
            (Glyph{{0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00}}));
}

TEST(FontPc8x8Test, HoldsTheRowsOfALetter) {
  EXPECT_EQ(kFontPc8x8[0x41],
            (Glyph{{0x0C, 0x1E, 0x33, 0x33, 0x3F, 0x33, 0x33, 0x00}}));
}

TEST(FontPc8x8Test, HoldsTheLastGlyphButOne) {
  EXPECT_EQ(kFontPc8x8[0xFE],
            (Glyph{{0x00, 0x00, 0x3C, 0x3C, 0x3C, 0x3C, 0x00, 0x00}}));
}

}  // namespace
}  // namespace ledcube
