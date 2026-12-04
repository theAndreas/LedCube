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
 * \brief A text in flash that runs once across the front face, x = 0, from the
 *        right to the left, a column each step, and is done once it has left.
 *
 * The front and the left are those the transformations name: ShiftForward()
 * moves towards x = 0, ShiftLeft() towards y = 0, so the text comes in at
 * y = 7 and reads towards it.
 *
 * Its characters are drawn in kFontSprite5x8, a dark column after each glyph;
 * the text is UTF-8, so the umlauts and the degree sign are written as they
 * are, while a character the font has no glyph for, and a byte that is no
 * UTF-8, is left out. An animation, as Animation.h says, for a Player, given
 * the text and the milliseconds of a step. It is a state machine of two
 * phases, as Animation.h shows: it runs, and once the text has left, the face
 * dark, it is done. A sketch that wants it again starts it anew, as Wordclock
 * starts its animations:
 *
 * \code{.cpp}
 * ledcube::Player<ledcube::ScrollingText> player;
 *
 * void loop() {
 *   if (player.IsDone()) {
 *     player.Start<ledcube::ScrollingText>(F("Hello"), uint16_t{100u});
 *   }
 *   ledcube::Discard(player.Update(cube, millis()));
 * }
 * \endcode
 *
 * A Playlist makes each animation by its default constructor; a text of its
 * own holds one and gives it its text, and an entry of it runs it as often as
 * it says:
 *
 * \code{.cpp}
 * class Greeting {
 *  public:
 *   Greeting() : text_{F("Hello"), uint16_t{100u}} {}
 *   void Step() { text_.Step(); }
 *   void Draw(ledcube::Frame& frame) const { text_.Draw(frame); }
 *   bool IsDone() const { return text_.IsDone(); }
 *   uint16_t GetMillisecondsPerStep() const {
 *     return text_.GetMillisecondsPerStep();
 *   }
 *
 *  private:
 *   ledcube::ScrollingText text_;
 * };
 * \endcode
 *
 * It takes 21 bytes of RAM on the AVR: the view of the text, the time of a
 * step, the text's width, its steps, where in the text the first glyph still
 * on the face lies, and its phase. Draw() reads from flash only the glyphs
 * from that one up to the face's right edge; Step() passes those that have
 * run out at the left, once each.
 */
class ScrollingText {
 public:
  /*!
   * \brief Makes the text, which starts with the face dark.
   *
   * \param[in] text The text, UTF-8 in flash, as `F()` gives it.
   * \param[in] milliseconds_per_column The time of a step; 0 for a step at each
   *                                    Player::Update() but the first.
   */
  ScrollingText(utl::flash_string_view text, uint16_t milliseconds_per_column);

  /*! \brief Moves the text left by a column, until it is done. */
  void Step();

  /*!
   * \brief Draws the text on the front face of `frame`, which it darkens first.
   *
   * \param[in,out] frame The frame to draw on.
   */
  void Draw(Frame& frame) const;

  /*! \brief Returns whether the text has left the face. */
  bool IsDone() const;

  /*! \brief Returns the time of a step, as it was made with. */
  uint16_t GetMillisecondsPerStep() const;

 private:
  enum class Phase : uint8_t {
    kRunning,  // the text comes in, crosses the face and leaves it
    kDone,     // the text has left, the face is dark
  };

  void StepRunning();
  void EnterDone();
  // Passes the glyphs at first_position_ that have run out at the left.
  void PassWhatHasRunOut();

  utl::flash_string_view text_;
  uint16_t milliseconds_per_column_;
  // The text's width in columns, a dark one after each glyph.
  uint32_t columns_;
  // The steps since the start, up to columns_ plus the face's 8: the column
  // at y shows the text's column step_ - 8 + y.
  uint32_t step_{0u};
  // Where in the text, and at which of its columns, the first glyph lies that
  // has not run out at the left; Draw() starts there.
  size_t first_position_{0u};
  uint32_t first_column_{0u};
  Phase phase_{Phase::kRunning};
};

}  // namespace ledcube

#endif  // LEDCUBE_SRC_LEDCUBE_TEXT_SCROLLINGTEXT_H_
