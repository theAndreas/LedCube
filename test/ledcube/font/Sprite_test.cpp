// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/font/Sprite.h"

#include <etl/array.h>
#include <gtest/gtest.h>
#include <stdint.h>

namespace ledcube {
namespace {

using Sprite = etl::array<uint8_t, 7>;

TEST(SpriteTableTest, HasASpriteForEachCharacterFromTheSpace) {
  EXPECT_EQ(kSpriteTable.size(), 101u);
}

TEST(SpriteTableTest, HoldsTheSpaceFirst) {
  EXPECT_EQ(kSpriteTable[0], (Sprite{{3, 8, 0x00, 0x00, 0x00, 0x00, 0x00}}));
}

TEST(SpriteTableTest, HoldsWidthHeightAndColumnsOfALetter) {
  EXPECT_EQ(kSpriteTable['A' - ' '],
            (Sprite{{4, 8, 0x7E, 0x11, 0x11, 0x7E, 0x00}}));
}

TEST(SpriteTableTest, HoldsTheLastUmlautLast) {
  EXPECT_EQ(kSpriteTable[100], (Sprite{{4, 8, 0x3C, 0x42, 0x42, 0x7C, 0x00}}));
}

}  // namespace
}  // namespace ledcube
