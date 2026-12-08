// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

/*!
 * \file
 * \brief BouncingPlane, a plane that moves back and forth along each axis.
 */

#ifndef LEDCUBE_SRC_LEDCUBE_EFFECT_BOUNCINGPLANE_H_
#define LEDCUBE_SRC_LEDCUBE_EFFECT_BOUNCINGPLANE_H_

#include <stdint.h>

#include "ledcube/Frame.h"
#include "ledcube/effect/BackAndForth.h"

namespace ledcube {

/*!
 * \brief A plane that moves through the cube and back, along z, then x, then y,
 *        a voxel a step.
 *
 * It starts as the bottom layer, rises to the top and falls back to it, turns
 * to the plane at x 0 and does the same along x, then along y, and is done
 * once back at y 0: 44 steps of 60 ms, 2.6 s, which a Playlist entry's runs
 * repeat. An animation, as Animation.h says, for a Player. 5 bytes of RAM.
 */
class BouncingPlane {
 public:
  /*!
   * \brief Moves the plane a voxel on, or turns it to the next axis once back
   *        at 0; once done, it stays at its end.
   */
  void Step();

  /*!
   * \brief Draws the plane on `frame`, which it darkens first.
   *
   * \param[in,out] frame The frame to draw on.
   */
  void Draw(Frame& frame) const;

  /*! \brief Returns whether it has bounced along each axis. */
  bool IsDone() const { return phase_ == Phase::kDone; }

  /*! \brief Returns the time of a step, 60 ms. */
  static constexpr uint16_t GetMillisecondsPerStep() {
    return kMillisecondsPerStep;
  }

 private:
  static constexpr uint16_t kMillisecondsPerStep{60u};

  enum class Phase : uint8_t {
    kBouncing,  // up along the axis and back
    kTurning,   // back at 0, to the next axis at the next step
    kDone       // back at 0 along y
  };

  void StepBouncing();
  void StepTurning();

  Phase phase_{Phase::kBouncing};
  Axis axis_{Axis::kZ};
  internal::BackAndForth bounce_{kLastCoordinate};
};

}  // namespace ledcube

#endif  // LEDCUBE_SRC_LEDCUBE_EFFECT_BOUNCINGPLANE_H_
