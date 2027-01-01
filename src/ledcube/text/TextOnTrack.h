// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#ifndef LEDCUBE_SRC_LEDCUBE_TEXT_TEXTONTRACK_H_
#define LEDCUBE_SRC_LEDCUBE_TEXT_TEXTONTRACK_H_

/*!
 * \file
 * \brief TextOnTrack, the text that the running text animations move along a
 *        track of columns.
 */

#include <stddef.h>
#include <stdint.h>

#include "ledcube/Frame.h"
#include "ledcube/font/FontSprite5x8.h"
#include "ledcube/text/glyph.h"

namespace ledcube {
/*! \cond */
namespace internal {

// The columns of voxels along z that a text runs along, one after another:
// it comes in at index 0 and leaves past the last.
struct Track {
  // The number of columns, 1 or more.
  uint8_t length;
  // The column at `index`, which lies below `length`.
  ColumnAt (*column_at)(uint8_t index);
};

/*
 * A text that runs along a track, a column each step, in kFontSprite5x8 with
 * a dark column after each glyph; a character the font has no glyph for, and
 * a byte that is no UTF-8, is left out. It holds where the text is, not the
 * text: an animation holds the text beside it, and gives it
 * the text and its track at each call, always the same text. So the text may
 * lie in the animation itself, as one it writes in RAM, and the animation
 * stays copyable. `Text` is utl::flash_string_view or utl::string_view, for
 * which TextOnTrack.cpp makes each function. It takes 14 bytes of RAM on the
 * AVR.
 */
class TextOnTrack {
 public:
  template <typename Text>
  explicit TextOnTrack(Text text);

  // Moves `text` a column on along `track`, until it has left.
  template <typename Text>
  void Step(Text text, Track track);

  /*
   * Draws the glyphs' columns of `text` that lie on `track` on `frame`. The
   * dark column after each glyph is not drawn: it stays as it is, as does
   * every voxel off the glyphs, so that a caller darkens the frame first.
   */
  template <typename Text>
  void Draw(Frame& frame, Text text, Track track) const;

  // Whether the text's last column has passed the last of `track`.
  bool HasLeft(Track track) const;

 private:
  // Passes the glyphs at first_position_ that have run out past the end of
  // `track`.
  template <typename Text>
  void PassWhatHasRunOut(Text text, Track track);
  // Draws those columns of `glyph`, the first of which is the text's column
  // `first_column`, that lie on `track`.
  void DrawGlyph(Frame& frame, Track track, uint32_t first_column,
                 SpriteGlyph const& glyph) const;

  // The text's width in columns, a dark one after each glyph.
  uint32_t columns_;
  // The steps since the start: the track's column at index i shows the
  // text's column step_ - 1 - i.
  uint32_t step_{0u};
  // Where in the text, and at which of its columns, the first glyph lies that
  // has not run out past the end of the track; Draw() starts there.
  size_t first_position_{0u};
  uint32_t first_column_{0u};
};

}  // namespace internal
/*! \endcond */
}  // namespace ledcube

#endif  // LEDCUBE_SRC_LEDCUBE_TEXT_TEXTONTRACK_H_
