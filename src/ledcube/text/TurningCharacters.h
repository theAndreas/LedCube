// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

/*!
 * \file
 * \brief TurningCharacters, the characters of a text in pairs on two faces,
 *        which turn about the cube's upright axis.
 */

#ifndef LEDCUBE_SRC_LEDCUBE_TEXT_TURNINGCHARACTERS_H_
#define LEDCUBE_SRC_LEDCUBE_TEXT_TURNINGCHARACTERS_H_

#include <stddef.h>
#include <stdint.h>
#include <utl/flash_string_view.h>
#include <utl/string_view.h>

#include "ledcube/Frame.h"
#include "ledcube/font/FontSprite5x8.h"

namespace ledcube {

/*!
 * \brief A text whose characters stand two at a time on opposite faces of the
 *        cube and turn together about its upright axis, a quarter at a time.
 *
 * The first character of a pair stands in the middle of the front, x = 0,
 * the second in the middle of the back, each reading from outside; the last
 * of a text of an odd number of characters stands alone. The pair holds for
 * 8 steps, then turns a quarter, a column each step along the ring of the 28
 * columns at the cube's edge, as CirclingText runs, so that in 7 steps each
 * character has gone round a corner onto the next side face; it does so four
 * times, holding after each quarter. Where the fourth quarter brings it back
 * to where it started, the next pair takes its place; after the last pair,
 * the cube is dark and the text is done.
 *
 * Its text is UTF-8 and drawn in kFontSprite5x8, as that of ScrollingText.
 * An animation for a Player:
 *
 * \code{.cpp}
 * ledcube::Player<ledcube::TurningCharacters> player;
 *
 * void loop() {
 *   if (player.IsDone()) {  // at the start, and after the last pair
 *     player.Start<ledcube::TurningCharacters>(F("Hello"), uint16_t{60u});
 *   }
 *   ledcube::Discard(player.Update(cube, millis()));
 * }
 * \endcode
 *
 * A Playlist makes each animation by its default constructor; a text of its
 * own holds one and gives it its text, as ScrollingText shows.
 *
 * It takes 23 bytes of RAM on the AVR.
 *
 * \tparam Text utl::flash_string_view for a text in flash, as TurningCharacters
 *              names it, or utl::string_view for one in RAM, as
 *              RamTurningCharacters names it, which stays as it is until the
 *              text is done.
 */
template <typename Text>
class BasicTurningCharacters {
 public:
  /*!
   * \brief Makes the text, its first pair on the front and the back, or done,
   *        the cube dark, where it has no character the font has a glyph for,
   *        as an empty one.
   *
   * \param[in] text The text, UTF-8, in flash or in RAM as `Text` says.
   * \param[in] milliseconds_per_step The time of a step; 0 for a step at each
   *                                  Player::Update() but the first.
   */
  BasicTurningCharacters(Text text, uint16_t milliseconds_per_step);

  /*! \brief Turns the pair a column on, or holds it a step, until done. */
  void Step();

  /*!
   * \brief Draws the pair where it is on `frame`, which it darkens first.
   *
   * \param[in,out] frame The frame to draw on.
   */
  void Draw(Frame& frame) const;

  /*! \brief Returns whether the last pair has gone round. */
  bool IsDone() const;

  /*! \brief Returns the time of a step, as it was made with. */
  uint16_t GetMillisecondsPerStep() const;

 private:
  enum class Phase : uint8_t {
    kHolding,  // The pair holds on its faces
    kTurning,  // The pair turns a quarter on
    kDone,     // The last pair has gone round, the cube is dark
  };

  void StepHolding();
  void StepTurning();
  // Enters kHolding with the next pair, of the next one or two characters
  // the font has a glyph for, or kDone where the text has none left.
  void EnterNextPair();
  // Whether it read a character the font has a glyph for into `glyph`, past
  // those it has none for.
  bool ReadNextCharacter(SpriteGlyph* glyph);
  void EnterHolding();
  void EnterTurning();
  void EnterDone();

  Text text_;
  uint16_t milliseconds_per_step_;
  // Where in the text the character after the pair starts.
  size_t position_{0u};
  // The pair: the character that started on the front, and the one that
  // started on the back, 0 columns wide in a pair of one.
  SpriteGlyph first_{};
  SpriteGlyph second_{};
  // The columns the pair has turned along the ring since it took its place.
  uint8_t turned_{0u};
  // The steps the pair has held where it stands.
  uint8_t held_{0u};
  // Done until the constructor has read the first pair.
  Phase phase_{Phase::kDone};
};

/*! \brief A TurningCharacters of a text in flash, as `F()` gives it. */
using TurningCharacters = BasicTurningCharacters<utl::flash_string_view>;

/*! \brief A TurningCharacters of a text in RAM. */
using RamTurningCharacters = BasicTurningCharacters<utl::string_view>;

}  // namespace ledcube

#endif  // LEDCUBE_SRC_LEDCUBE_TEXT_TURNINGCHARACTERS_H_
