// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

/*!
 * \file
 * \brief ScrollingText, a text that runs across the cube's front face.
 */

#ifndef LEDCUBE_SRC_LEDCUBE_TEXT_SCROLLINGTEXT_H_
#define LEDCUBE_SRC_LEDCUBE_TEXT_SCROLLINGTEXT_H_

#include <stddef.h>
#include <stdint.h>
#include <utl/flash_string_view.h>

#include "ledcube/Frame.h"

namespace ledcube {

/*!
 * \brief A text in flash that runs across the front face, x = 0, from the right
 *        to the left, a column each step, and starts again once it has left.
 *
 * The front and the left are those the transformations name: ShiftForward()
 * moves towards x = 0, ShiftLeft() towards y = 0, so the text comes in at
 * y = 7 and reads towards it.
 *
 * Its characters are drawn in kFontSprite5x8, a dark column after each glyph;
 * the text is UTF-8, so the umlauts and the degree sign are written as they
 * are, while a character the font has no glyph for, and a byte that is no
 * UTF-8, is left out. An animation, as Animation.h says, for a Player, given
 * the text and the milliseconds of a step:
 *
 * \code{.cpp}
 * ledcube::Player<ledcube::ScrollingText> player;
 *
 * void setup() {
 *   // ... cube.Begin(), cube.Start() and Timer1, as the README shows
 *   player.Start<ledcube::ScrollingText>(F("Hello"), uint16_t{100u});
 * }
 * \endcode
 *
 * A Playlist makes each animation by its default constructor; a text of its
 * own holds one and gives it its text:
 *
 * \code{.cpp}
 * class Greeting {
 *  public:
 *   Greeting() : text_{F("Hello"), uint16_t{100u}} {}
 *   void Tick(uint32_t elapsed) { text_.Tick(elapsed); }
 *   void Draw(ledcube::Frame& frame) const { text_.Draw(frame); }
 *
 *  private:
 *   ledcube::ScrollingText text_;
 * };
 * \endcode
 *
 * It takes 20 bytes of RAM on the AVR: the view of the text, the time of a
 * step, the text's width, where it has run to, and where in the text the
 * first glyph still on the face lies. Draw() reads from flash only the glyphs
 * from that one up to the face's right edge; Tick() passes those that have
 * run out at the left, once each, and reads the text from its start again
 * when the time goes back, as when it starts again.
 */
class ScrollingText {
 public:
  /*!
   * \brief Makes the text, which starts with the face dark.
   *
   * \param[in] text The text, UTF-8 in flash, as `F()` gives it.
   * \param[in] milliseconds_per_column The time of a step.
   *
   * \pre `milliseconds_per_column` is above 0: Tick() divides by it, so 0 is
   *      undefined.
   */
  ScrollingText(utl::flash_string_view text, uint16_t milliseconds_per_column);

  /*!
   * \brief Moves the text on to `elapsed` ms after its start.
   *
   * \param[in] elapsed The time since the start, in milliseconds.
   */
  void Tick(uint32_t elapsed);

  /*!
   * \brief Draws the text on the front face of `frame`, which it darkens first.
   *
   * \param[in,out] frame The frame to draw on.
   */
  void Draw(Frame& frame) const;

 private:
  // Passes the glyphs at first_position_ that have run out at the left.
  void PassWhatHasRunOut();

  utl::flash_string_view text_;
  uint16_t milliseconds_per_column_;
  // The text's width in columns, a dark one after each glyph.
  uint32_t columns_;
  // The steps since the text last started, up to columns_ plus the face's
  // 8: the column at y shows the text's column step_ - 8 + y.
  uint32_t step_{0u};
  // Where in the text, and at which of its columns, the first glyph lies that
  // has not run out at the left; Draw() starts there.
  size_t first_position_{0u};
  uint32_t first_column_{0u};
};

}  // namespace ledcube

#endif  // LEDCUBE_SRC_LEDCUBE_TEXT_SCROLLINGTEXT_H_
