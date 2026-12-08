// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

/*!
 * \file
 * \brief SpinningPlane, an upright plane that turns about the central axis.
 */

#ifndef LEDCUBE_SRC_LEDCUBE_EFFECT_SPINNINGPLANE_H_
#define LEDCUBE_SRC_LEDCUBE_EFFECT_SPINNINGPLANE_H_

#include <stdint.h>

#include "ledcube/Frame.h"

namespace ledcube {

/*!
 * \brief An upright plane through the cube's central axis, which turns about it
 *        as a windmill.
 *
 * Each layer shows the same line through the center, between two ends that
 * Cosine() and Sine() place on a circle, by DrawLine(). A step each 30 ms
 * turns it by 4 of the 256ths of a turn, a turn each 1.9 s; it runs on, never
 * done, and a Playlist ends it after the seconds of its entry. As the cube
 * has no middle voxel, the plane passes half a voxel beside the axis. An
 * animation, as Animation.h says, for a Player. A byte of RAM, the angle; in
 * flash Sine() with its table of 65 bytes and DrawLine(), unless the sketch
 * has them.
 */
class SpinningPlane {
 public:
  /*! \brief Turns the plane by 4 of the 256ths of a turn. */
  void Step();

  /*!
   * \brief Draws the plane on `frame`, which it darkens first.
   *
   * \param[in,out] frame The frame to draw on.
   */
  void Draw(Frame& frame) const;

  /*! \brief Returns false: the plane turns on and on. */
  static constexpr bool IsDone() { return false; }

  /*! \brief Returns the time of a step, 30 ms. */
  static constexpr uint16_t GetMillisecondsPerStep() {
    return kMillisecondsPerStep;
  }

 private:
  static constexpr uint16_t kMillisecondsPerStep{30u};

  // The angle of the plane, in 256ths of a turn: 0 along x.
  uint8_t angle_{0u};
};

}  // namespace ledcube

#endif  // LEDCUBE_SRC_LEDCUBE_EFFECT_SPINNINGPLANE_H_
