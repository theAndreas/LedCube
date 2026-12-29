// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

/*!
 * \file
 * \brief WaterWheel, a wheel that the water running over it turns.
 */

#ifndef LEDCUBE_SRC_LEDCUBE_EFFECT_WATERWHEEL_H_
#define LEDCUBE_SRC_LEDCUBE_EFFECT_WATERWHEEL_H_

#include <stdint.h>

#include "ledcube/Frame.h"

namespace ledcube {

/*! \cond */
namespace internal {

/*
 * The configuration of WaterWheel: a value is changed here, and the class's
 * block and docs/effects.md with it. A static_assert checks the bound of each
 * value that has one, beside it, or in the source file where the bound needs
 * the constants of that file.
 */
struct WaterWheelSettings {
  static constexpr uint16_t kMillisecondsPerStep{80u};
  // In 256ths of a turn: how far the wheel turns on a step.
  static constexpr uint8_t kAnglePerStep{8u};
};

}  // namespace internal
/*! \endcond */

/*!
 * \brief A water wheel: water runs in under the ceiling, falls down beside the
 *        wheel, turns it and runs off below it.
 *
 * The water runs on by a voxel a step, and the wheel of six paddles turns once
 * in 2.56 s, a step each 80 ms. An animation for a Player. 3 bytes of RAM and a
 * byte of padding on a processor of 32 bits. In flash DrawLine() and Sine()
 * with its table of 65 bytes, unless the sketch has them.
 */
class WaterWheel {
 public:
  /*!
   * \brief Makes the effect, which steps each `milliseconds_per_step`.
   *
   * \param[in] milliseconds_per_step The time of a step, its own 80 ms where
   *                                  left out; 0 for a step at each
   *                                  Player::Update() but the first.
   */
  explicit WaterWheel(uint16_t milliseconds_per_step =
                          internal::WaterWheelSettings::kMillisecondsPerStep);

  /*! \brief Lets the water run on, and the wheel with it. */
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
  uint8_t step_{0u};
  uint16_t milliseconds_per_step_;
};

}  // namespace ledcube

#endif  // LEDCUBE_SRC_LEDCUBE_EFFECT_WATERWHEEL_H_
