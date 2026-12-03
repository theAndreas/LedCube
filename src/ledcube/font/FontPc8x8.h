// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#ifndef LEDCUBE_SRC_LEDCUBE_FONT_FONTPC8X8_H_
#define LEDCUBE_SRC_LEDCUBE_FONT_FONTPC8X8_H_

/*!
 * \file
 * \brief kFontPc8x8, a font of 8x8 pixels for every character code.
 */

#include <Utl.h>
#include <stdint.h>
#include <utl/array.h>

namespace ledcube {

/*!
 * \brief A font of 8x8 pixels: a glyph for each of the 256 character codes.
 *
 * The codes are those of the IBM PC, code page 437, hence its name: the
 * ASCII characters, a smiley at 0x01, a heart at 0x03, the umlauts ae and Ae
 * at 0x84 and 0x8E, oe and Oe at 0x94 and 0x99, ue and Ue at 0x81 and 0x9A,
 * the degree sign at 0xF8.
 *
 * A glyph is 8 rows from top to bottom, a row one byte whose least
 * significant bit is the leftmost pixel. The table lies in flash, so a row is
 * read with `pgm_read_byte(&kFontPc8x8[code][row])`.
 */
// A declaration: its definition in the .cpp is constexpr, so it is
// initialized at compile time (M-4).
// NOLINTNEXTLINE(bugprone-dynamic-static-initializers)
extern utl::array<utl::array<uint8_t, 8>, 256> const kFontPc8x8;

}  // namespace ledcube

#endif  // LEDCUBE_SRC_LEDCUBE_FONT_FONTPC8X8_H_
