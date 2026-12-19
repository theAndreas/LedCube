// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

/*!
 * \file
 * \brief DiagonalPlane, a plane across the cube's diagonal that moves from a
 *        corner to the opposite one and back.
 */

#ifndef LEDCUBE_SRC_LEDCUBE_EFFECT_DIAGONALPLANE_H_
#define LEDCUBE_SRC_LEDCUBE_EFFECT_DIAGONALPLANE_H_

#include <stdint.h>

#include "ledcube/Frame.h"
#include "ledcube/effect/BackAndForth.h"

namespace ledcube {

/*! \cond */
namespace internal {

/*
 * The configuration of DiagonalPlane: a value is changed here, and the class's
 * block and the README with it. A static_assert checks the bound of each value
 * that has one, beside it, or in the source file where the bound needs the
 * constants of that file.
 */
struct DiagonalPlaneSettings {
  static constexpr uint16_t kMillisecondsPerStep{50u};
};

}  // namespace internal
/*! \endcond */

/*!
 * \brief The voxels whose x + y + z is the same, a plane across the diagonal
 *        from 0, 0, 0 to 7, 7, 7, which moves along it from the one corner to
 *        the other and back, its sum one more or less a step.
 *
 * It starts as the voxel at 0, 0, 0 and is done once back there: 42 steps,
 * 2.1 s. An animation for a Player. 4 bytes of RAM.
 */
class DiagonalPlane {
 public:
  /*!
   * \brief Moves the plane on by a sum; once done, it stays at its corner.
   */
  void Step();

  /*!
   * \brief Draws the plane on `frame`, which it darkens first.
   *
   * \param[in,out] frame The frame to draw on.
   */
  void Draw(Frame& frame) const;

  /*! \brief Returns whether it has come back to 0, 0, 0. */
  bool IsDone() const { return done_; }

  /*! \brief Returns the time of a step, 50 ms. */
  static constexpr uint16_t GetMillisecondsPerStep() {
    return internal::DiagonalPlaneSettings::kMillisecondsPerStep;
  }

 private:
  // The sum of the voxel at 7, 7, 7, the last plane.
  static constexpr uint8_t kLastSum{3u * kLastCoordinate};

  internal::BackAndForth sum_{kLastSum};
  bool done_{false};
};

}  // namespace ledcube

#endif  // LEDCUBE_SRC_LEDCUBE_EFFECT_DIAGONALPLANE_H_
