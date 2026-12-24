// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

/*!
 * \file
 * \brief Eraser, an eraser that wanders through the full cube and puts out what
 *        it touches.
 */

#ifndef LEDCUBE_SRC_LEDCUBE_EFFECT_ERASER_H_
#define LEDCUBE_SRC_LEDCUBE_EFFECT_ERASER_H_

#include <stdint.h>

#include "ledcube/Frame.h"
#include "ledcube/effect/Wanderer.h"

namespace ledcube {

/*! \cond */
namespace internal {

/*
 * The configuration of Eraser: a value is changed here, and the class's block
 * and docs/effects.md with it. A static_assert checks the bound of each value
 * that has one, beside it, or in the source file where the bound needs the
 * constants of that file.
 */
struct EraserSettings {
  static constexpr uint16_t kMillisecondsPerStep{30u};
  static constexpr uint16_t kSteps{400u};
};

}  // namespace internal
/*! \endcond */

/*!
 * \brief An eraser of 2 x 2 x 2 voxels that wanders through the full cube by
 *        chance and puts out what it touches.
 *
 * It starts with every voxel lit; it moves a voxel a step along an axis, turns
 * now and then into a direction of chance and turns back at a wall. It is done
 * after 400 steps, 12 s, whatever is left. An animation for a Player. 73 bytes
 * of RAM.
 */
class Eraser {
 public:
  /*!
   * \brief Makes the effect, which steps each `milliseconds_per_step`.
   *
   * \param[in] milliseconds_per_step The time of a step, its own 30 ms where
   *                                  left out; 0 for a step at each
   *                                  Player::Update() but the first.
   */
  explicit Eraser(uint16_t milliseconds_per_step =
                      internal::EraserSettings::kMillisecondsPerStep);

  /*!
   * \brief Moves the eraser a voxel on, and puts out the voxels there.
   */
  void Step();

  /*!
   * \brief Draws the effect on `frame`, whose voxels it darkens first.
   *
   * \param[in,out] frame The frame to draw on.
   */
  void Draw(Frame& frame) const;

  /*! \brief Returns whether the eraser has made its steps. */
  bool IsDone() const { return step_ == internal::EraserSettings::kSteps; }

  /*! \brief Returns the time of a step, as it was made with. */
  uint16_t GetMillisecondsPerStep() const { return milliseconds_per_step_; }

 private:
  internal::Wanderer corner_{Voxel{3u, 3u, 3u}};
  uint16_t step_{0u};
  Frame left_;
  uint16_t milliseconds_per_step_;
};

}  // namespace ledcube

#endif  // LEDCUBE_SRC_LEDCUBE_EFFECT_ERASER_H_
