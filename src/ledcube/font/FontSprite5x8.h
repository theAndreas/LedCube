// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#ifndef LEDCUBE_SRC_LEDCUBE_FONT_FONTSPRITE5X8_H_
#define LEDCUBE_SRC_LEDCUBE_FONT_FONTSPRITE5X8_H_

/*!
 * \file
 * \brief kFontSprite5x8, a proportional font from the space on.
 */

#include <Utl.h>
#include <stdint.h>
#include <utl/array.h>

namespace ledcube {

/*!
 * \brief A proportional font: a sprite for each character from the space, 0x20,
 *        to 0x7E, then the umlauts Ae, Oe, Ue, ae, oe and ue.
 *
 * The Sprite font of MaxMatrix, 5 columns by 8 rows at most, as Wordclock
 * names it too.
 *
 * A sprite is its width in columns, at most 5, its height, 8, and its 5
 * columns from left to right, a column one byte whose least significant bit
 * is the top pixel; the columns beyond its width are 0. The table lies in
 * flash, so a byte is read with `pgm_read_byte(&kFontSprite5x8[index][byte])`.
 */
// A declaration: its definition in the .cpp is constexpr, so it is
// initialized at compile time (M-4).
// NOLINTNEXTLINE(bugprone-dynamic-static-initializers)
extern utl::array<utl::array<uint8_t, 7>, 101> const kFontSprite5x8;

}  // namespace ledcube

#endif  // LEDCUBE_SRC_LEDCUBE_FONT_FONTSPRITE5X8_H_
