// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

/*!
 * \file
 * \brief CirclingArrow, an arrow that runs around the cube's side faces.
 */

#ifndef LEDCUBE_SRC_LEDCUBE_EFFECT_CIRCLINGARROW_H_
#define LEDCUBE_SRC_LEDCUBE_EFFECT_CIRCLINGARROW_H_

#include <stdint.h>

#include "ledcube/Frame.h"

namespace ledcube {

/*! \cond */
namespace internal {

/*
 * The configuration of CirclingArrow: a value is changed here, and the class's
 * block and docs/effects.md with it. A static_assert checks the bound of each
 * value that has one, beside it, or in the source file where the bound needs
 * the constants of that file.
 */
struct CirclingArrowSettings {
  static constexpr uint16_t kMillisecondsPerStep{60u};
};

}  // namespace internal
/*! \endcond */

/*!
 * \brief An arrow of 8 x 8 voxels that runs around the cube's four side faces,
 *        the way CirclingText runs.
 *
 * It is on its way across the front face from the right to the left, seen from
 * the front, and goes round once each 1.68 s. An animation for a Player. 3
 * bytes of RAM.
 */
class CirclingArrow {
 public:
  /*!
   * \brief Makes the effect, which steps each `milliseconds_per_step`.
   *
   * \param[in] milliseconds_per_step The time of a step, its own 60 ms where
   *                                  left out; 0 for a step at each
   *                                  Player::Update() but the first.
   */
  explicit CirclingArrow(
      uint16_t milliseconds_per_step =
          internal::CirclingArrowSettings::kMillisecondsPerStep);

  /*!
   * \brief Moves the arrow on by a column.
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
  // The column of the ring its tail lies at, 0 to 27.
  uint8_t tail_{0u};
  uint16_t milliseconds_per_step_;
};

}  // namespace ledcube

#endif  // LEDCUBE_SRC_LEDCUBE_EFFECT_CIRCLINGARROW_H_
