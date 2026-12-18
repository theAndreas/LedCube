// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

/*!
 * \file
 * \brief Tornado, a funnel that widens upward and turns about the central axis.
 */

#ifndef LEDCUBE_SRC_LEDCUBE_EFFECT_TORNADO_H_
#define LEDCUBE_SRC_LEDCUBE_EFFECT_TORNADO_H_

#include <stdint.h>

#include "ledcube/Frame.h"

namespace ledcube {

/*!
 * \brief A funnel about the cube's central axis, a voxel at the bottom and the
 *        cube's width at the top, of four strands that twist upward and turn
 *        about the axis.
 *
 * Each layer has a voxel of each strand, a quarter turn apart, on a circle of
 * a diameter as many voxels as the layer's number, where Cosine() and Sine()
 * place it. The strands twist a sixteenth of a turn a layer, half a turn over
 * the cube's height, and turn once each 0.96 s. An animation for a Player. A
 * byte of RAM; in flash Sine() with its table of 65 bytes, unless the sketch
 * has it.
 */
class Tornado {
 public:
  /*! \brief Turns the funnel by 8 of the 256ths of a turn. */
  void Step();

  /*!
   * \brief Draws the funnel on `frame`, which it darkens first.
   *
   * \param[in,out] frame The frame to draw on.
   */
  void Draw(Frame& frame) const;

  /*! \brief Returns false: the funnel turns on and on. */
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

#endif  // LEDCUBE_SRC_LEDCUBE_EFFECT_TORNADO_H_
