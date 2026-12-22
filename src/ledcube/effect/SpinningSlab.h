// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

/*!
 * \file
 * \brief SpinningSlab, an upright slab two voxels thick that turns about the
 *        central axis.
 */

#ifndef LEDCUBE_SRC_LEDCUBE_EFFECT_SPINNINGSLAB_H_
#define LEDCUBE_SRC_LEDCUBE_EFFECT_SPINNINGSLAB_H_

#include <stdint.h>

#include "ledcube/Frame.h"

namespace ledcube {

/*! \cond */
namespace internal {

/*
 * The configuration of SpinningSlab: a value is changed here, and the class's
 * block and the README with it. A static_assert checks the bound of each value
 * that has one, beside it, or in the source file where the bound needs the
 * constants of that file.
 */
struct SpinningSlabSettings {
  static constexpr uint16_t kMillisecondsPerStep{30u};
  // The angle the slab turns on a step, in 256ths of a turn.
  static constexpr uint8_t kAnglePerStep{4u};
};

}  // namespace internal
/*! \endcond */

/*!
 * \brief An upright slab about two voxels thick through the cube's central
 *        axis, which turns about it.
 *
 * It lights each voxel whose middle lies at most a voxel from the upright
 * plane through the axis, so that it lies symmetric about the axis, as
 * SpinningPlane, a voxel thin, cannot, since the cube has no middle voxel:
 * at the start the two rows beside the axis. It reaches across the cube to
 * its walls, and each layer shows the same, 16 to 22 voxels, the more where
 * it runs into the corners. It turns once each 1.9 s. An animation for a
 * Player. A byte of RAM; in flash Sine() with its table of 65 bytes, unless
 * the sketch has it.
 */
class SpinningSlab {
 public:
  /*! \brief Turns the slab by 4 of the 256ths of a turn. */
  void Step();

  /*!
   * \brief Draws the slab on `frame`, which it darkens first.
   *
   * \param[in,out] frame The frame to draw on.
   */
  void Draw(Frame& frame) const;

  /*! \brief Returns false: the slab turns on and on. */
  static constexpr bool IsDone() { return false; }

  /*! \brief Returns the time of a step, 30 ms. */
  static constexpr uint16_t GetMillisecondsPerStep() {
    return internal::SpinningSlabSettings::kMillisecondsPerStep;
  }

 private:
  // The angle of the slab, in 256ths of a turn: 0 along x.
  uint8_t angle_{0u};
};

}  // namespace ledcube

#endif  // LEDCUBE_SRC_LEDCUBE_EFFECT_SPINNINGSLAB_H_
