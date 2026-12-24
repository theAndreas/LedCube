// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

/*!
 * \file
 * \brief TogglingPoint, a point that wanders and switches each voxel it passes.
 */

#ifndef LEDCUBE_SRC_LEDCUBE_EFFECT_TOGGLINGPOINT_H_
#define LEDCUBE_SRC_LEDCUBE_EFFECT_TOGGLINGPOINT_H_

#include <stdint.h>

#include "ledcube/Frame.h"
#include "ledcube/effect/Wanderer.h"

namespace ledcube {

/*! \cond */
namespace internal {

/*
 * The configuration of TogglingPoint: a value is changed here, and the class's
 * block and docs/effects.md with it. A static_assert checks the bound of each
 * value that has one, beside it, or in the source file where the bound needs
 * the constants of that file.
 */
struct TogglingPointSettings {
  static constexpr uint16_t kMillisecondsPerStep{60u};
};

}  // namespace internal
/*! \endcond */

/*!
 * \brief A point that wanders through the cube by chance and switches each
 *        voxel it passes on, or off where it was on.
 *
 * It moves a voxel a step along an axis, turns now and then into a direction of
 * chance and turns back at a wall. The point itself is always lit. An animation
 * for a Player. 71 bytes of RAM.
 */
class TogglingPoint {
 public:
  /*!
   * \brief Makes the effect, which steps each `milliseconds_per_step`.
   *
   * \param[in] milliseconds_per_step The time of a step, its own 60 ms where
   *                                  left out; 0 for a step at each
   *                                  Player::Update() but the first.
   */
  explicit TogglingPoint(
      uint16_t milliseconds_per_step =
          internal::TogglingPointSettings::kMillisecondsPerStep);

  /*!
   * \brief Moves the point a voxel on and switches the voxel it comes to.
   */
  void Step();

  /*!
   * \brief Draws the effect on `frame`, whose voxels it darkens first.
   *
   * \param[in,out] frame The frame to draw on.
   */
  void Draw(Frame& frame) const;

  /*! \brief Returns false: it runs on and on. */
  static constexpr bool IsDone() { return false; }

  /*! \brief Returns the time of a step, as it was made with. */
  uint16_t GetMillisecondsPerStep() const { return milliseconds_per_step_; }

 private:
  internal::Wanderer point_{Voxel{3u, 3u, 3u}};
  Frame lit_;
  uint16_t milliseconds_per_step_;
};

}  // namespace ledcube

#endif  // LEDCUBE_SRC_LEDCUBE_EFFECT_TOGGLINGPOINT_H_
