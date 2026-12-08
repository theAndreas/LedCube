// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

/*!
 * \file
 * \brief PendulumWave, eight pendulums of slightly different paces.
 */

#ifndef LEDCUBE_SRC_LEDCUBE_EFFECT_PENDULUMWAVE_H_
#define LEDCUBE_SRC_LEDCUBE_EFFECT_PENDULUMWAVE_H_

#include <stdint.h>

#include "ledcube/Frame.h"

namespace ledcube {

/*!
 * \brief Eight pendulums side by side, each swinging at a slightly different
 *        pace, so that waves and patterns form among them and fall apart.
 *
 * The pendulum at x is the column at the y it has swung to, every layer, y
 * from Sine(): it swings 8 + x times in a round of 256 steps of 40 ms, 10.24
 * s, after which all meet at rest again, and it is done. A Playlist entry's
 * runs repeat it. An animation, as Animation.h says, for a Player. 2 bytes of
 * RAM.
 */
class PendulumWave {
 public:
  /*! \brief Swings the pendulums a step on; once done, they stay at rest. */
  void Step();

  /*!
   * \brief Draws the pendulums on `frame`, which it darkens first.
   *
   * \param[in,out] frame The frame to draw on.
   */
  void Draw(Frame& frame) const;

  /*! \brief Returns whether they have met at rest again after a round. */
  bool IsDone() const { return done_; }

  /*! \brief Returns the time of a step, 40 ms. */
  static constexpr uint16_t GetMillisecondsPerStep() {
    return kMillisecondsPerStep;
  }

 private:
  static constexpr uint16_t kMillisecondsPerStep{40u};

  // The steps of the round so far, 0 to 255; the pendulum at x has the angle
  // (8 + x) times it, in 256ths of a turn, which a byte wraps.
  uint8_t step_{0u};
  bool done_{false};
};

}  // namespace ledcube

#endif  // LEDCUBE_SRC_LEDCUBE_EFFECT_PENDULUMWAVE_H_
