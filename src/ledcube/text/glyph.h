// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#ifndef LEDCUBE_SRC_LEDCUBE_TEXT_GLYPH_H_
#define LEDCUBE_SRC_LEDCUBE_TEXT_GLYPH_H_

/*!
 * \file
 * \brief ReadNextGlyph(), DrawGlyphColumn() and DrawGlyphAcrossX(), which the
 *        text animations read and draw the glyphs of their text with.
 */

#include <stddef.h>
#include <stdint.h>
#include <utl/flash_string_view.h>
#include <utl/string_view.h>

#include "ledcube/Frame.h"
#include "ledcube/font/FontSprite5x8.h"

namespace ledcube {
/*! \cond */
namespace internal {

/*
 * Reads the glyph of the character at `*position` of `text`, UTF-8 in flash,
 * into `glyph` and moves `*position` past it; false for a character the font
 * has no glyph for, and for bytes that are no UTF-8. `*position` lies below
 * `text.size()`.
 */
bool ReadNextGlyph(utl::flash_string_view text, size_t* position,
                   SpriteGlyph* glyph);
// The same for a text in RAM.
bool ReadNextGlyph(utl::string_view text, size_t* position, SpriteGlyph* glyph);

/*
 * Reads the glyph of the next character of `text`, in flash or in RAM, from
 * `*position` on that the font has a glyph for into `glyph`, past those it has
 * none for, and moves `*position` past it; false where the rest of the text
 * has none, with `*position` at its end. Inline, as each text animation's own
 * loop was: in glyph.cpp the inliner placed it otherwise, and FlyingText took
 * 92 bytes of flash more on the Uno, here 28.
 */
template <typename Text>
inline bool ReadGlyphOfNextCharacter(Text text, size_t* position,
                                     SpriteGlyph* glyph) {
  bool found{false};
  while (!found && (*position < text.size())) {
    found = ReadNextGlyph(text, position, glyph);
  }
  return found;
}

/*
 * The column of a face that a glyph `width` wide starts at, so that it lies
 * in the middle, a column more to the left where it cannot lie in the middle
 * exactly. `width` is 1 to 8.
 */
constexpr uint8_t FirstColumnInTheMiddle(uint8_t width) {
  return static_cast<uint8_t>(static_cast<uint16_t>(kLedsPerSide - width) / 2u);
}

// The column of voxels along z at `x` and `y`, a type of its own, so that a
// position and a glyph's pixels cannot be swapped (FN-16).
struct ColumnAt {
  uint8_t x;
  uint8_t y;
};

/*
 * Draws `pixels`, a glyph's column whose bit 0 is its top pixel, on the
 * column `at` of `frame`, from the top layer down: it lights the voxels of
 * the bits set and darkens the others. `at` lies within the cube.
 */
void DrawGlyphColumn(Frame& frame, ColumnAt at, uint8_t pixels);

/*
 * Draws `glyph` in the middle of the plane across x at `x` of `frame`, read
 * from the front: its first column at the left, the lower y, as
 * FirstColumnInTheMiddle() places it. Only its columns change. `x` lies within
 * the cube.
 */
void DrawGlyphAcrossX(Frame& frame, uint8_t x, SpriteGlyph const& glyph);

}  // namespace internal
/*! \endcond */
}  // namespace ledcube

#endif  // LEDCUBE_SRC_LEDCUBE_TEXT_GLYPH_H_
