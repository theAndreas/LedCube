// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/font/FontSprite5x8.h"

#include <gtest/gtest.h>
#include <stdint.h>
#include <utl/array.h>

namespace ledcube {
namespace {

using Sprite = utl::array<uint8_t, 7>;

TEST(FontSprite5x8Test, HasASpriteForEachCharacterFromTheSpace) {
  EXPECT_EQ(kFontSprite5x8.size(), 101u);
}

TEST(FontSprite5x8Test, HoldsTheSpaceFirst) {
  EXPECT_EQ(kFontSprite5x8[0], (Sprite{{3, 8, 0x00, 0x00, 0x00, 0x00, 0x00}}));
}

TEST(FontSprite5x8Test, HoldsWidthHeightAndColumnsOfALetter) {
  EXPECT_EQ(kFontSprite5x8['A' - ' '],
            (Sprite{{4, 8, 0x7E, 0x11, 0x11, 0x7E, 0x00}}));
}

TEST(FontSprite5x8Test, HoldsTheLastUmlautLast) {
  EXPECT_EQ(kFontSprite5x8[100],
            (Sprite{{4, 8, 0x3C, 0x42, 0x42, 0x7C, 0x00}}));
}

}  // namespace
}  // namespace ledcube
