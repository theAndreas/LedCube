// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

/*!
 * \file
 * \brief Splash, a drop that falls and splashes a ring at the bottom.
 */

#ifndef LEDCUBE_SRC_LEDCUBE_EFFECT_SPLASH_H_
#define LEDCUBE_SRC_LEDCUBE_EFFECT_SPLASH_H_

#include <stdint.h>

#include "ledcube/Frame.h"

namespace ledcube {

/*!
 * \brief A drop, the 2 x 2 voxels about the central axis, that falls from the
 *        top layer to the bottom, and where it hits, a ring that spreads out
 *        across the bottom layer.
 *
 * 8 steps for the drop, then rings of radius 5, 7 and 9 half voxels by
 * DrawCircle(); done dark after 11 steps of 60 ms, 0.66 s, which a Playlist
 * entry's runs repeat. An animation, as Animation.h says, for a Player. A byte
 * of RAM; in flash DrawBox() and DrawCircle().
 */
class Splash {
 public:
  /*! \brief Lets the drop fall, or the ring spread; once done, stays dark. */
  void Step();

  /*!
   * \brief Draws the drop or the ring on `frame`, which it darkens first.
   *
   * \param[in,out] frame The frame to draw on.
   */
  void Draw(Frame& frame) const;

  /*! \brief Returns whether the ring has spread out and gone. */
  bool IsDone() const;

  /*! \brief Returns the time of a step, 60 ms. */
  static constexpr uint16_t GetMillisecondsPerStep() {
    return kMillisecondsPerStep;
  }

 private:
  static constexpr uint16_t kMillisecondsPerStep{60u};

  // The steps made: the drop falls through 0 to 7, the ring spreads at 8 to
  // 10, and at 11 it is done.
  uint8_t steps_{0u};
};

}  // namespace ledcube

#endif  // LEDCUBE_SRC_LEDCUBE_EFFECT_SPLASH_H_
