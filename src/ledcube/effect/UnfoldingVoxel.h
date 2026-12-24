// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

/*!
 * \file
 * \brief UnfoldingVoxel, a voxel drawn out to a line, a plane and the whole
 *        cube, and back.
 */

#ifndef LEDCUBE_SRC_LEDCUBE_EFFECT_UNFOLDINGVOXEL_H_
#define LEDCUBE_SRC_LEDCUBE_EFFECT_UNFOLDINGVOXEL_H_

#include <stdint.h>

#include "ledcube/Frame.h"
#include "ledcube/effect/BackAndForth.h"

namespace ledcube {

/*! \cond */
namespace internal {

/*
 * The configuration of UnfoldingVoxel: a value is changed here, and the class's
 * block and docs/effects.md with it. A static_assert checks the bound of each
 * value that has one, beside it, or in the source file where the bound needs
 * the constants of that file.
 */
struct UnfoldingVoxelSettings {
  static constexpr uint16_t kMillisecondsPerStep{50u};
};

}  // namespace internal
/*! \endcond */

/*!
 * \brief A voxel that is drawn out to a line along x, the line to a plane along
 *        y and the plane to the whole cube along z, and back again.
 *
 * It starts as the voxel at 0, 0, 0; each of the three takes 7 steps. It is
 * done as that voxel again, after 42 steps, 2.1 s. An animation for a Player. 6
 * bytes of RAM.
 */
class UnfoldingVoxel {
 public:
  /*!
   * \brief Makes the effect, which steps each `milliseconds_per_step`.
   *
   * \param[in] milliseconds_per_step The time of a step, its own 50 ms where
   *                                  left out; 0 for a step at each
   *                                  Player::Update() but the first.
   */
  explicit UnfoldingVoxel(
      uint16_t milliseconds_per_step =
          internal::UnfoldingVoxelSettings::kMillisecondsPerStep);

  /*!
   * \brief Draws it out, or in again, by a voxel.
   */
  void Step();

  /*!
   * \brief Draws the effect on `frame`, whose voxels it darkens first.
   *
   * \param[in,out] frame The frame to draw on.
   */
  void Draw(Frame& frame) const;

  /*! \brief Returns whether it is the voxel at 0, 0, 0 again. */
  bool IsDone() const { return done_; }

  /*! \brief Returns the time of a step, as it was made with. */
  uint16_t GetMillisecondsPerStep() const { return milliseconds_per_step_; }

 private:
  // The steps it is drawn out: 7 along x, then along y, then along z.
  internal::BackAndForth position_{3u * kLastCoordinate};
  bool done_{false};
  uint16_t milliseconds_per_step_;
};

}  // namespace ledcube

#endif  // LEDCUBE_SRC_LEDCUBE_EFFECT_UNFOLDINGVOXEL_H_
