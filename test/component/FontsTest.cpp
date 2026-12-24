// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later
//
// A sketch that shows the glyphs of the library's fonts: docs/effects.md's
// "Fonts", kFontPc8x8 read from flash and kFontSprite5x8 by ReadGlyph().

#include <Arduino.h>
#include <gtest/gtest.h>
#include <stdint.h>
#include <utl/status.h>

#include "ledcube/Frame.h"
#include "ledcube/animation/Player.h"
#include "ledcube/font/FontSprite5x8.h"
#include "ledcube/text/ScrollingText.h"
#include "test/support/board.h"
#include "test/support/fixtures/component/FontsFixture.h"
#include "test/support/frames.h"

namespace ledcube {
namespace {

/*!
 * Test that kFontPc8x8, as a sketch reads it from flash, row by row with
 * pgm_read_byte(), onto the front face, its top row in the top layer, shows
 * its half blocks where they lie.
 *
 * - The lower half block, 0xDC, lights the lower four layers of the face.
 * - The upper half block, 0xDF, the upper four.
 */
TEST_F(FontsTest, ShowsTheHalfBlocksOfThePcFontWhereTheyLie) {
  Board board;
  Start(board);

  Frame const lower{
      Show(board, [](Frame& frame) { DrawPcGlyphOnTheFront(frame, 0xDCu); })};
  Frame const upper{
      Show(board, [](Frame& frame) { DrawPcGlyphOnTheFront(frame, 0xDFu); })};

  EXPECT_EQ(CountLit(lower), 32u);
  EXPECT_EQ(GlyphColumnAt(lower, 0u, 0u), 0xF0u);
  EXPECT_EQ(CountLit(upper), 32u);
  EXPECT_EQ(GlyphColumnAt(upper, 0u, 7u), 0x0Fu);
}

/*!
 * Test that ReadGlyph() reads for the umlaut ae, 0xE4, the glyph that
 * ScrollingText shows of it, written in UTF-8 as a sketch writes it.
 *
 * - The glyph is 4 columns wide.
 * - Scrolled in by 4 steps, the text shows those columns at the right of the
 *   front face.
 */
TEST_F(FontsTest, ShowsTheGlyphReadGlyphReadsForAnUmlaut) {
  Board board;
  Start(board);
  Player<ScrollingText> player;
  player.Start<ScrollingText>(F("\xC3\xA4"), uint16_t{100u});

  SpriteGlyph glyph{};
  utl::Status const read{ReadGlyph(0xE4u, &glyph)};
  Frame const shown{SeeAtStep(board, player, 100u, 4u)};

  EXPECT_EQ(read, utl::Status::Ok());
  EXPECT_EQ(glyph.width, 4u);
  EXPECT_EQ(glyph.columns[0], 0x20u);
  EXPECT_EQ(glyph.columns[1], 0x56u);
  EXPECT_EQ(glyph.columns[2], 0x56u);
  EXPECT_EQ(glyph.columns[3], 0x78u);
  EXPECT_EQ(GlyphColumnAt(shown, 0u, 4u), 0x20u);
  EXPECT_EQ(GlyphColumnAt(shown, 0u, 5u), 0x56u);
  EXPECT_EQ(GlyphColumnAt(shown, 0u, 6u), 0x56u);
  EXPECT_EQ(GlyphColumnAt(shown, 0u, 7u), 0x78u);
}

/*!
 * Test that ReadGlyph() reads for the degree sign, 0xB0, the glyph that
 * ScrollingText shows of it, written in UTF-8.
 *
 * - The glyph is 3 columns wide.
 * - Scrolled in by 3 steps, the text shows those columns at the right of the
 *   front face.
 */
TEST_F(FontsTest, ShowsTheGlyphReadGlyphReadsForTheDegreeSign) {
  Board board;
  Start(board);
  Player<ScrollingText> player;
  player.Start<ScrollingText>(F("\xC2\xB0"), uint16_t{100u});

  SpriteGlyph glyph{};
  utl::Status const read{ReadGlyph(0xB0u, &glyph)};
  Frame const shown{SeeAtStep(board, player, 100u, 3u)};

  EXPECT_EQ(read, utl::Status::Ok());
  EXPECT_EQ(glyph.width, 3u);
  EXPECT_EQ(glyph.columns[0], 0x02u);
  EXPECT_EQ(glyph.columns[1], 0x05u);
  EXPECT_EQ(glyph.columns[2], 0x02u);
  EXPECT_EQ(GlyphColumnAt(shown, 0u, 5u), 0x02u);
  EXPECT_EQ(GlyphColumnAt(shown, 0u, 6u), 0x05u);
  EXPECT_EQ(GlyphColumnAt(shown, 0u, 7u), 0x02u);
}

}  // namespace
}  // namespace ledcube
