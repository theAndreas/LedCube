// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

/*!
 * \file
 * \brief ArrivingText, a text whose characters come in round the left of the
 *        cube, fly from the back to the front and flash.
 */

#ifndef LEDCUBE_SRC_LEDCUBE_TEXT_ARRIVINGTEXT_H_
#define LEDCUBE_SRC_LEDCUBE_TEXT_ARRIVINGTEXT_H_

#include <stddef.h>
#include <stdint.h>
#include <utl/flash_string_view.h>
#include <utl/string_view.h>

#include "ledcube/Frame.h"
#include "ledcube/font/FontSprite5x8.h"

namespace ledcube {

/*!
 * \brief A text whose characters arrive one after another: each comes in at the
 *        left, turns a quarter round the cube onto its back, flies to the front
 *        and flashes there.
 *
 * A character comes in at the corner of the front and the left, x = 0 and
 * y = 0, and runs a column each step along the ring of the 28 columns at the
 * cube's edge, as CirclingText runs, along the left side and round its corner
 * with the back into the middle of the back, x = 7, where it reads from the
 * front. From there it flies a plane forward each step, as FlyingText flies,
 * to the front, x = 0, where it flashes three times, each a step dark and a
 * step lit; the step after, the next character comes in. Once the last has
 * flashed, the cube is dark and the text is done.
 *
 * Its text is UTF-8 and drawn in kFontSprite5x8, as that of ScrollingText.
 * An animation for a Player:
 *
 * \code{.cpp}
 * ledcube::Player<ledcube::ArrivingText> player;
 *
 * void loop() {
 *   if (player.IsDone()) {  // at the start, and after the last character
 *     player.Start<ledcube::ArrivingText>(F("Hello"), uint16_t{60u});
 *   }
 *   ledcube::Discard(player.Update(cube, millis()));
 * }
 * \endcode
 *
 * A Playlist makes each animation by its default constructor; a text of its
 * own holds one and gives it its text, as ScrollingText shows.
 *
 * It takes 18 bytes of RAM on the AVR.
 *
 * \tparam Text utl::flash_string_view for a text in flash, as ArrivingText
 *              names it, or utl::string_view for one in RAM, as RamArrivingText
 *              names it, which stays as it is until the text is done.
 */
template <typename Text>
class BasicArrivingText {
 public:
  /*!
   * \brief Makes the text, the last column of its first character at the corner
   *        where it comes in, or done, the cube dark, where it has none the
   *        font has a glyph for, as an empty one.
   *
   * \param[in] text The text, UTF-8, in flash or in RAM as `Text` says.
   * \param[in] milliseconds_per_step The time of a step; 0 for a step at each
   *                                  Player::Update() but the first.
   */
  BasicArrivingText(Text text, uint16_t milliseconds_per_step);

  /*!
   * \brief Moves the character a column or a plane on, or on with its flashes,
   *        until the text is done.
   */
  void Step();

  /*!
   * \brief Draws the character where it is on `frame`, which it darkens first.
   *
   * \param[in,out] frame The frame to draw on.
   */
  void Draw(Frame& frame) const;

  /*! \brief Returns whether the last character has flashed. */
  bool IsDone() const;

  /*! \brief Returns the time of a step, as it was made with. */
  uint16_t GetMillisecondsPerStep() const;

 private:
  enum class Phase : uint8_t {
    kRunning,   // The character runs along the ring onto the back
    kFlying,    // The character flies from the back to the front
    kFlashing,  // The character flashes at the front
    kDone,      // The last character has flashed, the cube is dark
  };

  void StepRunning();
  void StepFlying();
  void StepFlashing();
  void DrawRunning(Frame& frame) const;
  // Enters kRunning with the next character the font has a glyph for, or
  // kDone where the text has none left.
  void EnterNextCharacter();
  // Whether it read a character the font has a glyph for into glyph_, past
  // those it has none for.
  bool ReadNextCharacter();
  void EnterRunning();
  void EnterFlying();
  void EnterFlashing();
  void EnterDone();

  Text text_;
  uint16_t milliseconds_per_step_;
  // Where in the text the character after the one that arrives starts.
  size_t position_{0u};
  SpriteGlyph glyph_{};
  // Where on the ring the character's first column is while it runs; its
  // columns before the corner where it comes in have not yet come in.
  uint8_t on_ring_{0u};
  // The plane across x the character is at while it flies, from 7 at the
  // back to 0.
  uint8_t plane_{0u};
  // The steps since the character reached the front, while it flashes: dark
  // at each odd one.
  uint8_t flashed_{0u};
  // Done until the constructor has read the first character.
  Phase phase_{Phase::kDone};
};

/*! \brief An ArrivingText of a text in flash, as `F()` gives it. */
using ArrivingText = BasicArrivingText<utl::flash_string_view>;

/*! \brief An ArrivingText of a text in RAM. */
using RamArrivingText = BasicArrivingText<utl::string_view>;

}  // namespace ledcube

#endif  // LEDCUBE_SRC_LEDCUBE_TEXT_ARRIVINGTEXT_H_
