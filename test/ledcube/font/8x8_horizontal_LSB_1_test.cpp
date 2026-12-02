// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/font/8x8_horizontal_LSB_1.h"

#include <gtest/gtest.h>
#include <stdint.h>
#include <utl/array.h>

namespace ledcube {
namespace {

using Glyph = utl::array<uint8_t, 8>;

TEST(FontTest, HasAGlyphForEveryCharacterCode) {
  EXPECT_EQ(kFont.size(), 256u);
}

TEST(FontTest, HasEightRowsInAGlyph) { EXPECT_EQ(kFont[0].size(), 8u); }

TEST(FontTest, HoldsTheFirstGlyph) {
  EXPECT_EQ(kFont[0x00],
            (Glyph{{0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00}}));
}

TEST(FontTest, HoldsTheRowsOfALetter) {
  EXPECT_EQ(kFont[0x41],
            (Glyph{{0x0C, 0x1E, 0x33, 0x33, 0x3F, 0x33, 0x33, 0x00}}));
}

TEST(FontTest, HoldsTheLastGlyphButOne) {
  EXPECT_EQ(kFont[0xFE],
            (Glyph{{0x00, 0x00, 0x3C, 0x3C, 0x3C, 0x3C, 0x00, 0x00}}));
}

}  // namespace
}  // namespace ledcube
