// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

/*!
 * \file
 * \brief SineWave, a wave that runs out from the cube's central axis.
 */

#ifndef LEDCUBE_SRC_LEDCUBE_EFFECT_SINEWAVE_H_
#define LEDCUBE_SRC_LEDCUBE_EFFECT_SINEWAVE_H_

#include <stdint.h>

#include "ledcube/Frame.h"

namespace ledcube {

/*!
 * \brief A sine wave that runs out from the cube's central axis, as a surface
 *        of one voxel in each column.
 *
 * Each column lights the voxel at the height of the wave there: the sine of
 * the time, less the column's distance to the axis, so that the crests move
 * outward, 4 voxels apart. A step each 4 ms moves the wave by a 256th of a
 * turn, so that a wave passes each 1024 ms; it runs on and on, never done,
 * and a Playlist ends it after the seconds of its entry. An animation, as
 * Animation.h says, for a Player:
 *
 * \code{.cpp}
 * ledcube::Player<ledcube::SineWave> player;
 *
 * void setup() {
 *   // ... cube.Begin(), cube.Start() and Timer1, as the README shows
 *   player.Start<ledcube::SineWave>();
 * }
 * \endcode
 *
 * It takes a byte of RAM, the phase. In flash it takes its distances, a
 * table of 16 bytes read for each of the 64 columns when it draws, and
 * Sine() with its table of 65 bytes, unless the sketch has them already.
 */
class SineWave {
 public:
  /*! \brief Moves the wave on by a 256th of a turn. */
  void Step();

  /*!
   * \brief Draws the wave on `frame`, which it darkens first.
   *
   * \param[in,out] frame The frame to draw on.
   */
  void Draw(Frame& frame) const;

  /*! \brief Returns false: a wave runs on and on. */
  static constexpr bool IsDone() { return false; }

  /*! \brief Returns the time of a step, 4 ms. */
  static constexpr uint16_t GetMillisecondsPerStep() {
    return kMillisecondsPerStep;
  }

 private:
  // 256 steps of the phase, a turn, each 1024 ms.
  static constexpr uint16_t kMillisecondsPerStep{4u};

  // The angle of the wave at the central axis, in 256ths of a turn.
  uint8_t phase_{0u};
};

}  // namespace ledcube

#endif  // LEDCUBE_SRC_LEDCUBE_EFFECT_SINEWAVE_H_
