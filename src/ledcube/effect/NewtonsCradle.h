// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

/*!
 * \file
 * \brief NewtonsCradle, four balls in a row of which the first and the last
 *        swing out in turn.
 */

#ifndef LEDCUBE_SRC_LEDCUBE_EFFECT_NEWTONSCRADLE_H_
#define LEDCUBE_SRC_LEDCUBE_EFFECT_NEWTONSCRADLE_H_

#include <stdint.h>

#include "ledcube/Frame.h"

namespace ledcube {

/*! \cond */
namespace internal {

/*
 * The configuration of NewtonsCradle: a value is changed here, and the class's
 * block and docs/effects.md with it. A static_assert checks the bound of each
 * value that has one, beside it, or in the source file where the bound needs
 * the constants of that file.
 */
struct NewtonsCradleSettings {
  static constexpr uint16_t kMillisecondsPerStep{70u};
};

}  // namespace internal
/*! \endcond */

/*!
 * \brief Newton's cradle: four balls in a row under a beam, of which the one at
 *        the left and the one at the right swing out in turn.
 *
 * The balls are a voxel wide along y and 2 x 2 voxels across it. The left one
 * swings out and back, hits the row, and the right one swings out and back. It
 * is done at rest after 14 steps, 0.98 s. An animation for a Player. 3 bytes of
 * RAM.
 */
class NewtonsCradle {
 public:
  /*!
   * \brief Makes the effect, which steps each `milliseconds_per_step`.
   *
   * \param[in] milliseconds_per_step The time of a step, its own 70 ms where
   *                                  left out; 0 for a step at each
   *                                  Player::Update() but the first.
   */
  explicit NewtonsCradle(
      uint16_t milliseconds_per_step =
          internal::NewtonsCradleSettings::kMillisecondsPerStep);

  /*!
   * \brief Swings the ball that is out on by a step.
   */
  void Step();

  /*!
   * \brief Draws the effect on `frame`, whose voxels it darkens first.
   *
   * \param[in,out] frame The frame to draw on.
   */
  void Draw(Frame& frame) const;

  /*! \brief Returns whether both balls have swung out and back. */
  bool IsDone() const { return step_ == kSteps; }

  /*! \brief Returns the time of a step, as it was made with. */
  uint16_t GetMillisecondsPerStep() const { return milliseconds_per_step_; }

 private:
  // The steps of the swing of one ball, of kSwing in the source.
  static constexpr uint8_t kStepsPerSwing{7u};
  static constexpr uint8_t kSteps{2u * kStepsPerSwing};

  uint8_t step_{0u};
  uint16_t milliseconds_per_step_;
};

}  // namespace ledcube

#endif  // LEDCUBE_SRC_LEDCUBE_EFFECT_NEWTONSCRADLE_H_
