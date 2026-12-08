// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

/*!
 * \file
 * \brief PulsingCube, a cube of edges that grows from the center and shrinks.
 */

#ifndef LEDCUBE_SRC_LEDCUBE_EFFECT_PULSINGCUBE_H_
#define LEDCUBE_SRC_LEDCUBE_EFFECT_PULSINGCUBE_H_

#include <stdint.h>

#include "ledcube/Frame.h"
#include "ledcube/effect/BackAndForth.h"

namespace ledcube {

/*!
 * \brief The edges of a cube about the center, which grows a voxel on each side
 *        a step, from the eight voxels about the center to the edges of the
 *        cube, and shrinks back.
 *
 * Done once back at the center: 6 steps of 100 ms, 0.6 s, which a Playlist
 * entry's runs repeat. An animation, as Animation.h says, for a Player.
 * 4 bytes of RAM; it draws by DrawBox().
 */
class PulsingCube {
 public:
  /*!
   * \brief Grows or shrinks the cube by a voxel on each side; once done, it
   *        stays at the center.
   */
  void Step();

  /*!
   * \brief Draws the cube on `frame`, which it darkens first.
   *
   * \param[in,out] frame The frame to draw on.
   */
  void Draw(Frame& frame) const;

  /*! \brief Returns whether it has grown and shrunk back to the center. */
  bool IsDone() const { return done_; }

  /*! \brief Returns the time of a step, 100 ms. */
  static constexpr uint16_t GetMillisecondsPerStep() {
    return kMillisecondsPerStep;
  }

 private:
  static constexpr uint16_t kMillisecondsPerStep{100u};
  // The voxels it grows by on each side, beyond the eight about the center.
  static constexpr uint8_t kMostGrown{3u};

  internal::BackAndForth bounce_{kMostGrown};
  bool done_{false};
};

}  // namespace ledcube

#endif  // LEDCUBE_SRC_LEDCUBE_EFFECT_PULSINGCUBE_H_
