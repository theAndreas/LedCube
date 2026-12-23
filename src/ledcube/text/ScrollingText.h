// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

/*!
 * \file
 * \brief ScrollingText, a text that runs across the cube's front face.
 */

#ifndef LEDCUBE_SRC_LEDCUBE_TEXT_SCROLLINGTEXT_H_
#define LEDCUBE_SRC_LEDCUBE_TEXT_SCROLLINGTEXT_H_

#include <stdint.h>
#include <utl/flash_string_view.h>
#include <utl/string_view.h>

#include "ledcube/Frame.h"
#include "ledcube/text/TextOnTrack.h"

namespace ledcube {

/*!
 * \brief A text that runs once across the front face, x = 0, from the right to
 *        the left, a column each step, and is done once it has left.
 *
 * The front and the left are those the transformations name: ShiftForward()
 * moves towards x = 0, ShiftLeft() towards y = 0, so the text comes in at
 * y = 7 and reads towards it.
 *
 * Its characters are drawn in kFontSprite5x8, a dark column after each glyph;
 * the text is UTF-8, so the umlauts and the degree sign are written as they
 * are, while a character the font has no glyph for, and a byte that is no
 * UTF-8, is left out. An animation for a Player, as Animation.h says; a sketch
 * that wants it again once it is done starts it anew:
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
 * It takes 21 bytes of RAM on the AVR. Draw() reads from flash only the
 * glyphs from the first still on the face up to its right edge; Step() passes
 * those that have run out at the left, once each.
 *
 * \tparam Text utl::flash_string_view for a text in flash, as ScrollingText
 *              names it, or utl::string_view for one in RAM, as
 *              RamScrollingText names it, which stays as it is until the text
 *              is done.
 */
template <typename Text>
class BasicScrollingText {
 public:
  /*!
   * \brief Makes the text, which starts with the face dark.
   *
   * \param[in] text The text, UTF-8, in flash or in RAM as `Text` says.
   * \param[in] milliseconds_per_column The time of a step; 0 for a step at each
   *                                    Player::Update() but the first.
   */
  BasicScrollingText(Text text, uint16_t milliseconds_per_column);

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
    kRunning,  // The text comes in, crosses the face and leaves it
    kDone,     // The text has left, the face is dark
  };

  void StepRunning();
  void EnterDone();

  Text text_;
  internal::TextOnTrack on_track_;
  uint16_t milliseconds_per_column_;
  Phase phase_{Phase::kRunning};
};

/*! \brief A ScrollingText of a text in flash, as `F()` gives it. */
using ScrollingText = BasicScrollingText<utl::flash_string_view>;

/*! \brief A ScrollingText of a text in RAM. */
using RamScrollingText = BasicScrollingText<utl::string_view>;

}  // namespace ledcube

#endif  // LEDCUBE_SRC_LEDCUBE_TEXT_SCROLLINGTEXT_H_
