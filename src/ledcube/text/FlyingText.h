// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

/*!
 * \file
 * \brief FlyingText, a text whose characters fly from the back to the front.
 */

#ifndef LEDCUBE_SRC_LEDCUBE_TEXT_FLYINGTEXT_H_
#define LEDCUBE_SRC_LEDCUBE_TEXT_FLYINGTEXT_H_

#include <stddef.h>
#include <stdint.h>
#include <utl/flash_string_view.h>

#include "ledcube/Frame.h"
#include "ledcube/font/FontSprite5x8.h"

namespace ledcube {

/*!
 * \brief A text in flash whose characters fly one after another from the back
 *        of the cube to its front, where each holds for a while.
 *
 * A character appears in the middle of the back plane, x = 7, flies a plane
 * forward each step, holds at the front, x = 0, for 8 steps, and is gone as
 * the next appears at the back; once the last has held, the cube is dark and
 * the text is done. A text without a character the font has a glyph for, as
 * an empty one, is done at once, the cube dark. The front and the left are
 * those the transformations name, as for ScrollingText: x = 0 is the front, y =
 * 0 the left.
 *
 * Its characters are drawn in kFontSprite5x8, each in the middle of its
 * plane; the text is UTF-8, so the umlauts and the degree sign are written
 * as they are, while a character the font has no glyph for, and a byte that
 * is no UTF-8, is left out. A state machine of three phases, as Animation.h
 * shows: a character flies, holds, and after the last the text is done. An
 * animation for a Player, given the text and the milliseconds of a step:
 *
 * \code{.cpp}
 * ledcube::Player<ledcube::FlyingText> player;
 *
 * void loop() {
 *   if (player.IsDone()) {  // at the start, and after the last character
 *     player.Start<ledcube::FlyingText>(F("Hello"), uint16_t{60u});
 *   }
 *   ledcube::Discard(player.Update(cube, millis()));
 * }
 * \endcode
 *
 * A Playlist makes each animation by its default constructor; a text of its
 * own holds one and gives it its text, as ScrollingText shows.
 *
 * It takes 17 bytes of RAM on the AVR: the view of the text, the time of a
 * step, where in the text it has read to, the glyph that flies, the plane it
 * is at, the steps it has held, and its phase.
 */
class FlyingText {
 public:
  /*!
   * \brief Makes the text, its first character at the back, or done where it
   *        has none the font has a glyph for.
   *
   * \param[in] text The text, UTF-8 in flash, as `F()` gives it.
   * \param[in] milliseconds_per_step The time of a step; 0 for a step at each
   *                                  Player::Update() but the first.
   */
  FlyingText(utl::flash_string_view text, uint16_t milliseconds_per_step);

  /*!
   * \brief Moves the character a plane forward, or on with its hold, until the
   *        text is done.
   */
  void Step();

  /*!
   * \brief Draws the character where it is on `frame`, which it darkens first.
   *
   * \param[in,out] frame The frame to draw on.
   */
  void Draw(Frame& frame) const;

  /*! \brief Returns whether the last character has held at the front. */
  bool IsDone() const;

  /*! \brief Returns the time of a step, as it was made with. */
  uint16_t GetMillisecondsPerStep() const;

 private:
  enum class Phase : uint8_t {
    kFlying,   // the character flies from the back to the front
    kHolding,  // the character holds at the front
    kDone,     // the last character has held, the cube is dark
  };

  void StepFlying();
  void StepHolding();
  // Enters kFlying with the next character the font has a glyph for, or
  // kDone where the text has none left.
  void EnterNextCharacter();
  // Whether it read a character the font has a glyph for into glyph_, past
  // those it has none for.
  bool ReadNextCharacter();
  void EnterFlying();
  void EnterHolding();
  void EnterDone();

  utl::flash_string_view text_;
  uint16_t milliseconds_per_step_;
  // Where in the text the character after the one that flies starts.
  size_t position_{0u};
  SpriteGlyph glyph_{};
  // The plane across x the character is at, from 7 at the back to 0.
  uint8_t plane_{0u};
  // The steps the character has held at the front.
  uint8_t held_{0u};
  // Done until the constructor has read the first character.
  Phase phase_{Phase::kDone};
};

}  // namespace ledcube

#endif  // LEDCUBE_SRC_LEDCUBE_TEXT_FLYINGTEXT_H_
