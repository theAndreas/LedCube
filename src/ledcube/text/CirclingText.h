// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

/*!
 * \file
 * \brief CirclingText, a text that runs once round the cube's four side faces.
 */

#ifndef LEDCUBE_SRC_LEDCUBE_TEXT_CIRCLINGTEXT_H_
#define LEDCUBE_SRC_LEDCUBE_TEXT_CIRCLINGTEXT_H_

#include <stdint.h>
#include <utl/flash_string_view.h>
#include <utl/string_view.h>

#include "ledcube/Frame.h"
#include "ledcube/text/TextOnTrack.h"

namespace ledcube {

/*!
 * \brief A text that runs once round the cube as a belt, across its four side
 *        faces, a column each step, and is done once it has gone round.
 *
 * The belt is the ring of the 28 columns at the cube's edge. The text comes
 * in at the right of the front face, x = 0 and y = 7, runs across the front
 * to the left as ScrollingText does, and on round the corner across the
 * left side, the back and the right side, so that it reads from outside on
 * each face; it leaves at the corner where it came in. A text longer than
 * the ring comes in there while its start leaves.
 *
 * Its text is UTF-8 and drawn in kFontSprite5x8, as that of ScrollingText.
 * An animation for a Player:
 *
 * \code{.cpp}
 * ledcube::Player<ledcube::CirclingText> player;
 *
 * void loop() {
 *   if (player.IsDone()) {  // at the start, and once the text has gone round
 *     player.Start<ledcube::CirclingText>(F("Hello"), uint16_t{100u});
 *   }
 *   ledcube::Discard(player.Update(cube, millis()));
 * }
 * \endcode
 *
 * A Playlist makes each animation by its default constructor; a text of its
 * own holds one and gives it its text, as ScrollingText shows.
 *
 * It takes 21 bytes of RAM on the AVR. Draw() reads from flash only the
 * glyphs from the first still on the ring up to the newest column; Step()
 * passes those that have run out, once each.
 *
 * \tparam Text utl::flash_string_view for a text in flash, as CirclingText
 *              names it, or utl::string_view for one in RAM, as RamCirclingText
 *              names it, which stays as it is until the text is done.
 */
template <typename Text>
class BasicCirclingText {
 public:
  /*!
   * \brief Makes the text, which starts with the cube dark.
   *
   * \param[in] text The text, UTF-8, in flash or in RAM as `Text` says.
   * \param[in] milliseconds_per_column The time of a step; 0 for a step at each
   *                                    Player::Update() but the first.
   */
  BasicCirclingText(Text text, uint16_t milliseconds_per_column);

  /*! \brief Moves the text on round the ring by a column, until it is done. */
  void Step();

  /*!
   * \brief Draws the text on the ring of `frame`, which it darkens first.
   *
   * \param[in,out] frame The frame to draw on.
   */
  void Draw(Frame& frame) const;

  /*! \brief Returns whether the text has gone round and left the ring. */
  bool IsDone() const;

  /*! \brief Returns the time of a step, as it was made with. */
  uint16_t GetMillisecondsPerStep() const;

 private:
  enum class Phase : uint8_t {
    kRunning,  // The text comes in, goes round the ring and leaves it
    kDone,     // The text has left, the cube is dark
  };

  void StepRunning();
  void EnterDone();

  Text text_;
  internal::TextOnTrack on_track_;
  uint16_t milliseconds_per_column_;
  Phase phase_{Phase::kRunning};
};

/*! \brief A CirclingText of a text in flash, as `F()` gives it. */
using CirclingText = BasicCirclingText<utl::flash_string_view>;

/*! \brief A CirclingText of a text in RAM. */
using RamCirclingText = BasicCirclingText<utl::string_view>;

}  // namespace ledcube

#endif  // LEDCUBE_SRC_LEDCUBE_TEXT_CIRCLINGTEXT_H_
