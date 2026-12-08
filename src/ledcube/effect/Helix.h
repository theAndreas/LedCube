// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

/*!
 * \file
 * \brief Helix, a double helix that turns about the central axis.
 */

#ifndef LEDCUBE_SRC_LEDCUBE_EFFECT_HELIX_H_
#define LEDCUBE_SRC_LEDCUBE_EFFECT_HELIX_H_

#include <stdint.h>

#include "ledcube/Frame.h"

namespace ledcube {

/*!
 * \brief A double helix about the cube's central axis: two strands opposite
 *        each other, which twist a quarter turn each two layers, a turn over
 *        the cube's height, and turn about the axis.
 *
 * A voxel of each strand in each layer, where Cosine() and Sine() place it on
 * a circle. A step each 30 ms turns it by 4 of the 256ths of a turn, a turn
 * each 1.9 s; it runs on, never done, and a Playlist ends it after the
 * seconds of its entry. An animation, as Animation.h says, for a Player. A
 * byte of RAM, the phase; in flash Sine() with its table of 65 bytes, unless
 * the sketch has it.
 */
class Helix {
 public:
  /*! \brief Turns the helix by 4 of the 256ths of a turn. */
  void Step();

  /*!
   * \brief Draws the helix on `frame`, which it darkens first.
   *
   * \param[in,out] frame The frame to draw on.
   */
  void Draw(Frame& frame) const;

  /*! \brief Returns false: the helix turns on and on. */
  static constexpr bool IsDone() { return false; }

  /*! \brief Returns the time of a step, 30 ms. */
  static constexpr uint16_t GetMillisecondsPerStep() {
    return kMillisecondsPerStep;
  }

 private:
  static constexpr uint16_t kMillisecondsPerStep{30u};

  // The angle of the first strand in the bottom layer, in 256ths of a turn.
  uint8_t phase_{0u};
};

}  // namespace ledcube

#endif  // LEDCUBE_SRC_LEDCUBE_EFFECT_HELIX_H_
