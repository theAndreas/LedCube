// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#ifndef LEDCUBE_SRC_LEDCUBE_FONT_FONTSPRITE5X8_H_
#define LEDCUBE_SRC_LEDCUBE_FONT_FONTSPRITE5X8_H_

/*!
 * \file
 * \brief kFontSprite5x8, a proportional font from the space on, and
 *        ReadGlyph(), which reads a glyph of it.
 */

#include <Utl.h>
#include <stdint.h>
#include <utl/array.h>
#include <utl/status.h>

#include "ledcube/attributes.h"

namespace ledcube {

/*! \brief The columns of a glyph of kFontSprite5x8, the widest one's. */
constexpr uint8_t kSpriteColumns{5u};

/*!
 * \brief A glyph of kFontSprite5x8: its width, and its columns.
 *
 * 6 bytes: the table needs no height, as each column is one byte, 8 pixels,
 * the height of every glyph.
 */
struct SpriteGlyph {
  uint8_t width; /*!< Its width in columns, 1 to 5. */
  /*!
   * \brief Its columns from the left, each a byte whose least significant bit
   *        is the top pixel; those from `width` on are 0.
   */
  utl::array<uint8_t, kSpriteColumns> columns;
};

/*!
 * \brief A proportional font: a glyph for each character from the space, 0x20,
 *        to 0x7F, then the umlauts Ae, Oe, Ue, ae, oe and ue, then the degree
 *        sign.
 *
 * The Sprite font of MaxMatrix, 5 columns by 8 rows at most, as Wordclock
 * names it too, and in Wordclock's order. 618 bytes of flash, where it lies,
 * so a glyph is read with ReadGlyph().
 */
// A declaration: its definition in the .cpp is constexpr, so it is
// initialized at compile time (M-4).
// NOLINTNEXTLINE(bugprone-dynamic-static-initializers)
extern utl::array<SpriteGlyph, 103> const kFontSprite5x8;

/*!
 * \brief Reads the glyph of `code_point` from kFontSprite5x8 in flash.
 *
 * A code point of Unicode, which is that of Latin-1 up to 0xFF: `0xE4` for
 * ae, `0xB0` for the degree sign.
 *
 * \code{.cpp}
 * ledcube::SpriteGlyph glyph{};
 * if (ledcube::ReadGlyph('A', &glyph).IsOk()) {
 *   // glyph.width columns, glyph.columns[0] the leftmost
 * }
 * \endcode
 *
 * \param[in] code_point The character, as its code point.
 * \param[out] glyph The glyph; left as it is on an error.
 * \return Ok, or Error::kOutOfRange if the font has no glyph for `code_point`.
 */
LEDCUBE_NODISCARD utl::Status ReadGlyph(uint32_t code_point,
                                        SpriteGlyph* glyph);

}  // namespace ledcube

#endif  // LEDCUBE_SRC_LEDCUBE_FONT_FONTSPRITE5X8_H_
