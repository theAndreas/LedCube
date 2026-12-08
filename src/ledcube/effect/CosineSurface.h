// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

/*!
 * \file
 * \brief CosineSurface, a surface that undulates as cos(x) + cos(y).
 */

#ifndef LEDCUBE_SRC_LEDCUBE_EFFECT_COSINESURFACE_H_
#define LEDCUBE_SRC_LEDCUBE_EFFECT_COSINESURFACE_H_

#include <stdint.h>

#include "ledcube/Frame.h"

namespace ledcube {

/*!
 * \brief A surface of one voxel in each column, at the height of cos(x + phase)
 *        + cos(y + phase), a wave across the cube along each axis, which moves
 *        on with the phase.
 *
 * The heights run from the bottom, where both cosines are -1, to the top,
 * where both are 1, rounded to the nearest layer. A step each 20 ms moves the
 * phase by 4 of the 256ths of a turn, a turn each 1.28 s; it runs on, never
 * done, and a Playlist ends it after the seconds of its entry. An animation, as
 * Animation.h says, for a Player. A byte of RAM, the phase; in flash Cosine()
 * with its table, unless the sketch has it already.
 */
class CosineSurface {
 public:
  /*! \brief Moves the phase on by 4 of the 256ths of a turn. */
  void Step();

  /*!
   * \brief Draws the surface on `frame`, which it darkens first.
   *
   * \param[in,out] frame The frame to draw on.
   */
  void Draw(Frame& frame) const;

  /*! \brief Returns false: a surface runs on and on. */
  static constexpr bool IsDone() { return false; }

  /*! \brief Returns the time of a step, 20 ms. */
  static constexpr uint16_t GetMillisecondsPerStep() {
    return kMillisecondsPerStep;
  }

 private:
  static constexpr uint16_t kMillisecondsPerStep{20u};

  // The angle at the corner of x 0 and y 0, in 256ths of a turn.
  uint8_t phase_{0u};
};

}  // namespace ledcube

#endif  // LEDCUBE_SRC_LEDCUBE_EFFECT_COSINESURFACE_H_
