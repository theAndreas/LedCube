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

/*! \cond */
namespace internal {

/*
 * The configuration of SpinningPlane: a value is changed here, and the class's
 * block and the README with it. A static_assert checks the bound of each value
 * that has one, beside it, or in the source file where the bound needs the
 * constants of that file.
 */
struct SpinningPlaneSettings {
  static constexpr uint16_t kMillisecondsPerStep{30u};
  // The angle the plane turns on a step, in 256ths of a turn.
  static constexpr uint8_t kAnglePerStep{4u};
};

}  // namespace internal
/*! \endcond */

/*!
 * \brief An upright plane through the cube's central axis, which turns about it
 *        as a windmill.
 *
 * Each layer shows the same line through the center; the plane turns once
 * each 1.9 s. As the cube has no middle voxel, the plane passes half a voxel
 * beside the axis. An animation for a Player. A byte of RAM; in flash Sine()
 * with its table of 65 bytes and DrawLine(), unless the sketch has them.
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
    return internal::SpinningPlaneSettings::kMillisecondsPerStep;
  }

 private:
  // The angle of the plane, in 256ths of a turn: 0 along x.
  uint8_t angle_{0u};
};

}  // namespace ledcube

#endif  // LEDCUBE_SRC_LEDCUBE_EFFECT_SPINNINGPLANE_H_
