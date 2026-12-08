// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

/*!
 * \file
 * \brief PulsingSphere, the shell of a sphere that grows from the center and
 *        shrinks.
 */

#ifndef LEDCUBE_SRC_LEDCUBE_EFFECT_PULSINGSPHERE_H_
#define LEDCUBE_SRC_LEDCUBE_EFFECT_PULSINGSPHERE_H_

#include <stdint.h>

#include "ledcube/Frame.h"
#include "ledcube/effect/BackAndForth.h"

namespace ledcube {

/*!
 * \brief The shell of a sphere about the center, whose radius grows half a
 *        voxel a step, from the eight voxels about the center until it touches
 *        the faces of the cube, and shrinks back.
 *
 * The variant of PulsingCube with a sphere. Its radius runs from 3 half voxels,
 * the eight voxels about the center, which 2 would show as well, to 8. Done
 * once back at the center: 10 steps of 80 ms, 0.8 s, which a Playlist entry's
 * runs repeat. An
 * animation, as Animation.h says, for a Player. 4 bytes of RAM; it draws by
 * DrawSphere().
 */
class PulsingSphere {
 public:
  /*! \brief Grows or shrinks the sphere by half a voxel. */
  void Step();

  /*!
   * \brief Draws the shell on `frame`, which it darkens first.
   *
   * \param[in,out] frame The frame to draw on.
   */
  void Draw(Frame& frame) const;

  /*! \brief Returns whether it has grown and shrunk back to the center. */
  bool IsDone() const { return done_; }

  /*! \brief Returns the time of a step, 80 ms. */
  static constexpr uint16_t GetMillisecondsPerStep() {
    return kMillisecondsPerStep;
  }

 private:
  static constexpr uint16_t kMillisecondsPerStep{80u};
  // The radius, in half voxels, from 3, the eight voxels about the center, to
  // 8, which touches the faces.
  static constexpr uint8_t kLeastRadius{3u};
  static constexpr uint8_t kMostGrown{5u};

  internal::BackAndForth bounce_{kMostGrown};
  bool done_{false};
};

}  // namespace ledcube

#endif  // LEDCUBE_SRC_LEDCUBE_EFFECT_PULSINGSPHERE_H_
