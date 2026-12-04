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

#include "ledcube/Frame.h"
#include "ledcube/text/TextOnTrack.h"

namespace ledcube {

/*!
 * \brief A text in flash that runs once round the cube as a belt, across its
 *        four side faces, a column each step, and is done once it has gone
 *        round.
 *
 * The belt is the ring of the 28 columns at the cube's edge. The text comes
 * in at the right of the front face, x = 0 and y = 7, runs across the front
 * to the left as ScrollingText does, and on round the corner across the
 * left side, the back and the right side, so that it reads from outside on
 * each face; it leaves at the corner where it came in. A text longer than
 * the ring comes in there while its start leaves. The front and the left are
 * those the transformations name, as for ScrollingText: x = 0 is the front,
 * y = 0 the left.
 *
 * Its characters are drawn in kFontSprite5x8, a dark column after each glyph;
 * the text is UTF-8, so the umlauts and the degree sign are written as they
 * are, while a character the font has no glyph for, and a byte that is no
 * UTF-8, is left out. The voxels inside the ring stay dark. A state machine
 * of two phases, as Animation.h shows: it runs, and once the text has gone
 * round, the cube dark, it is done. An animation for a Player, given the text
 * and the milliseconds of a step:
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
 * It takes 21 bytes of RAM on the AVR, as ScrollingText does: the view of
 * the text, the time of a step, the text's width, its steps, where in the
 * text the first glyph still on the ring lies, and its phase. Draw() reads
 * from flash only the glyphs from that one up to the newest column; Step()
 * passes those that have run out, once each.
 */
class CirclingText {
 public:
  /*!
   * \brief Makes the text, which starts with the cube dark.
   *
   * \param[in] text The text, UTF-8 in flash, as `F()` gives it.
   * \param[in] milliseconds_per_column The time of a step; 0 for a step at each
   *                                    Player::Update() but the first.
   */
  CirclingText(utl::flash_string_view text, uint16_t milliseconds_per_column);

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
    kRunning,  // the text comes in, goes round the ring and leaves it
    kDone,     // the text has left, the cube is dark
  };

  void StepRunning();
  void EnterDone();

  utl::flash_string_view text_;
  internal::TextOnTrack on_track_;
  uint16_t milliseconds_per_column_;
  Phase phase_{Phase::kRunning};
};

}  // namespace ledcube

#endif  // LEDCUBE_SRC_LEDCUBE_TEXT_CIRCLINGTEXT_H_
