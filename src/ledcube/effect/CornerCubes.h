// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

/*!
 * \file
 * \brief CornerCubes, eight small cubes in the corners that slide along the
 *        edges and pass one another.
 */

#ifndef LEDCUBE_SRC_LEDCUBE_EFFECT_CORNERCUBES_H_
#define LEDCUBE_SRC_LEDCUBE_EFFECT_CORNERCUBES_H_

#include <stdint.h>

#include "ledcube/Frame.h"
#include "ledcube/effect/small_cube.h"
#include "ledcube/graphics/point.h"

namespace ledcube {

/*! \cond */
namespace internal {

/*
 * The configuration of CornerCubes: a value is changed here, and the class's
 * block and docs/effects.md with it. A static_assert checks the bound of each
 * value that has one, beside it, or in the source file where the bound needs
 * the constants of that file.
 */
struct CornerCubesSettings {
  static constexpr uint16_t kMillisecondsPerStep{80u};
};

}  // namespace internal
/*! \endcond */

/*!
 * \brief Eight cubes of 2 x 2 x 2 voxels in the corners of the cube that change
 *        places along its edges, passing through one another.
 *
 * The two of each edge along x slide to each other's corner, then those along
 * y, then those along z, 6 steps each. It is done after 18 steps, 1.44 s. An
 * animation for a Player. 3 bytes of RAM.
 */
class CornerCubes {
 public:
  /*!
   * \brief Makes the effect, which steps each `milliseconds_per_step`.
   *
   * \param[in] milliseconds_per_step The time of a step, its own 80 ms where
   *                                  left out; 0 for a step at each
   *                                  Player::Update() but the first.
   */
  explicit CornerCubes(uint16_t milliseconds_per_step =
                           internal::CornerCubesSettings::kMillisecondsPerStep);

  /*!
   * \brief Slides the cubes by a voxel.
   */
  void Step();

  /*!
   * \brief Draws the effect on `frame`, whose voxels it darkens first.
   *
   * \param[in,out] frame The frame to draw on.
   */
  void Draw(Frame& frame) const;

  /*! \brief Returns whether the cubes have slid along each axis. */
  bool IsDone() const { return step_ == kSteps; }

  /*! \brief Returns the time of a step, as it was made with. */
  uint16_t GetMillisecondsPerStep() const { return milliseconds_per_step_; }

 private:
  static constexpr uint8_t kSteps{internal::kAxes * internal::kLastSmallCube};

  uint8_t step_{0u};
  uint16_t milliseconds_per_step_;
};

}  // namespace ledcube

#endif  // LEDCUBE_SRC_LEDCUBE_EFFECT_CORNERCUBES_H_
