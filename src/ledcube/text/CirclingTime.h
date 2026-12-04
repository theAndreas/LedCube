// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

/*!
 * \file
 * \brief CirclingTime, a time of day that runs once round the cube's four side
 *        faces.
 */

#ifndef LEDCUBE_SRC_LEDCUBE_TEXT_CIRCLINGTIME_H_
#define LEDCUBE_SRC_LEDCUBE_TEXT_CIRCLINGTIME_H_

#include <stddef.h>
#include <stdint.h>
#include <utl/array.h>
#include <utl/string_view.h>

#include "ledcube/Frame.h"
#include "ledcube/text/TextOnTrack.h"
#include "ledcube/text/TimeOfDay.h"

namespace ledcube {

/*!
 * \brief A time of day that runs once round the cube as a belt, as "HH:MM", a
 *        column each step, and is done once it has gone round.
 *
 * It runs as CirclingText runs a text: it comes in at the right of the front
 * face, x = 0 and y = 7, runs across the front to the left, and on round the
 * corner across the left side, the back and the right side, so that it reads
 * from outside on each face, and leaves at the corner where it came in. The
 * time is written in 24 hours, the hours and the minutes in two digits each,
 * as "09:05", in kFontSprite5x8 with a dark column after each glyph. A time
 * beyond the day, an hour from 24 or a minute from 60, as a clock that is
 * not set may give, runs as "--:--".
 *
 * The animation does not count the time on: it shows the time it is made
 * with. Where the time comes from, a clock chip, `millis()` or the network,
 * is the sketch's; it starts the animation anew with the time of then once
 * it is done:
 *
 * \code{.cpp}
 * ledcube::Player<ledcube::CirclingTime> player;
 *
 * void loop() {
 *   if (player.IsDone()) {  // at the start, and once the time has gone round
 *     // hours and minutes, as the sketch's clock keeps them
 *     player.Start<ledcube::CirclingTime>(ledcube::TimeOfDay{hours, minutes},
 *                                         uint16_t{80u});
 *   }
 *   ledcube::Discard(player.Update(cube, millis()));
 * }
 * \endcode
 *
 * A Playlist makes each animation by its default constructor, anew for
 * each run; a time of its own holds one and gives it the time it reads from
 * its clock there, as ScrollingText shows for a text.
 *
 * A state machine of two phases, as Animation.h shows: it runs, and once the
 * time has gone round, the cube dark, it is done.
 *
 * It takes 22 bytes of RAM on the AVR: the 5 characters of the time, the
 * time of a step, the text's width, its steps, where in the text the first
 * glyph still on the ring lies, and its phase. It holds its text in itself,
 * so a copy runs on as the original would.
 */
class CirclingTime {
 public:
  /*!
   * \brief Makes the time, which starts with the cube dark.
   *
   * \param[in] time The time to show; one beyond the day shows as "--:--".
   * \param[in] milliseconds_per_column The time of a step; 0 for a step at each
   *                                    Player::Update() but the first.
   */
  CirclingTime(TimeOfDay time, uint16_t milliseconds_per_column);

  /*! \brief Moves the time on round the ring by a column, until it is done. */
  void Step();

  /*!
   * \brief Draws the time on the ring of `frame`, which it darkens first.
   *
   * \param[in,out] frame The frame to draw on.
   */
  void Draw(Frame& frame) const;

  /*! \brief Returns whether the time has gone round and left the ring. */
  bool IsDone() const;

  /*! \brief Returns the time of a step, as it was made with. */
  uint16_t GetMillisecondsPerStep() const;

 private:
  // "HH:MM".
  static constexpr size_t kTextLength{5u};
  using Text = utl::array<char, kTextLength>;

  enum class Phase : uint8_t {
    kRunning,  // the time comes in, goes round the ring and leaves it
    kDone,     // the time has left, the cube is dark
  };

  static Text Write(TimeOfDay time);
  // The view of text_, made at each call, so that a copy reads its own.
  utl::string_view View() const;
  void StepRunning();
  void EnterDone();

  Text text_;
  internal::TextOnTrack on_track_;
  uint16_t milliseconds_per_column_;
  Phase phase_{Phase::kRunning};
};

}  // namespace ledcube

#endif  // LEDCUBE_SRC_LEDCUBE_TEXT_CIRCLINGTIME_H_
