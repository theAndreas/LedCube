// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

/*!
 * \file
 * \brief BitPatterns, patterns of bit operations on the coordinates of a voxel
 *        and the time, one after another.
 */

#ifndef LEDCUBE_SRC_LEDCUBE_EFFECT_BITPATTERNS_H_
#define LEDCUBE_SRC_LEDCUBE_EFFECT_BITPATTERNS_H_

#include <stdint.h>

#include "ledcube/Frame.h"

namespace ledcube {

/*!
 * \brief Four patterns in turn, each lighting a voxel where an expression of
 *        bit operations on its x, y and z and the steps of the pattern holds.
 *
 * Bands of x ^ y ^ z that move along the diagonal, a Sierpinski tetrahedron
 * that rises through the cube, a checkerboard whose squares are 1, 2 and 4
 * voxels wide in turn, and planes across the diagonal that move toward
 * 0, 0, 0. Each pattern for 64 steps, 3.2 s; done and dark after the last,
 * 12.8 s. An animation for a Player. 2 bytes of RAM.
 */
class BitPatterns {
 public:
  /*!
   * \brief Moves the pattern on by a step, or on to the next pattern after its
   *        64th; once done, it stays dark.
   */
  void Step();

  /*!
   * \brief Draws the pattern on `frame`, whose every voxel it writes.
   *
   * \param[in,out] frame The frame to draw on.
   */
  void Draw(Frame& frame) const;

  /*! \brief Returns whether it has shown the last pattern. */
  bool IsDone() const { return pattern_ == kPatterns; }

  /*! \brief Returns the time of a step, 50 ms. */
  static constexpr uint16_t GetMillisecondsPerStep() {
    return kMillisecondsPerStep;
  }

 private:
  static constexpr uint16_t kMillisecondsPerStep{50u};
  static constexpr uint8_t kPatterns{4u};
  static constexpr uint8_t kStepsPerPattern{64u};

  // The pattern it shows, kPatterns once done.
  uint8_t pattern_{0u};
  // The steps made in the pattern.
  uint8_t time_{0u};
};

}  // namespace ledcube

#endif  // LEDCUBE_SRC_LEDCUBE_EFFECT_BITPATTERNS_H_
