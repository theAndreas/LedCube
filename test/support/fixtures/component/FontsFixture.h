// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later
//
// What the tests of test/component/FontsTest.cpp share.

#ifndef LEDCUBE_TEST_SUPPORT_FIXTURES_COMPONENT_FONTSFIXTURE_H_
#define LEDCUBE_TEST_SUPPORT_FIXTURES_COMPONENT_FONTSFIXTURE_H_

#include <avr/pgmspace.h>
#include <stdint.h>
#include <utl/bit.h>

#include "ledcube/Frame.h"
#include "ledcube/animation/Player.h"
#include "ledcube/font/FontPc8x8.h"
#include "ledcube/text/ScrollingText.h"
#include "test/support/board.h"

namespace ledcube {

class FontsTest : public CleanBoard {
 protected:
  /*
   * Draws the glyph of `code` of kFontPc8x8 on the front face of a dark
   * `frame`, as a sketch reads it from flash: its top row in the top layer,
   * the leftmost pixel of a row at y 0.
   */
  static void DrawPcGlyphOnTheFront(Frame& frame, uint8_t code) {
    frame.ClearVoxels();
    for (uint8_t row{0u}; row < kLedsPerSide; row++) {
      uint8_t const pixels{pgm_read_byte(&kFontPc8x8[code][row])};
      uint8_t const z{static_cast<uint8_t>(kLastCoordinate - row)};
      for (uint8_t y{0u}; y < kLedsPerSide; y++) {
        if (utl::Bit<uint8_t>::ReadBit(pixels, y)) {
          frame.SetVoxelFast(0u, y, z);
        }
      }
    }
  }
};

}  // namespace ledcube

#endif  // LEDCUBE_TEST_SUPPORT_FIXTURES_COMPONENT_FONTSFIXTURE_H_
