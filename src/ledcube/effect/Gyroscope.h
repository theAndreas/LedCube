// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

/*!
 * \file
 * \brief Gyroscope, two rings that turn within each other about a core.
 */

#ifndef LEDCUBE_SRC_LEDCUBE_EFFECT_GYROSCOPE_H_
#define LEDCUBE_SRC_LEDCUBE_EFFECT_GYROSCOPE_H_

#include <stdint.h>

#include "ledcube/Frame.h"

namespace ledcube {

/*! \cond */
namespace internal {

/*
 * The configuration of Gyroscope: a value is changed here, and the class's
 * block and docs/effects.md with it. A static_assert checks the bound of each
 * value that has one, beside it, or in the source file where the bound needs
 * the constants of that file.
 */
struct GyroscopeSettings {
  static constexpr uint16_t kMillisecondsPerStep{40u};
  // In 256ths of a turn: how far the outer ring turns on a step, and the inner
  // one within it.
  static constexpr uint8_t kAnglePerStep{2u};
  static constexpr uint8_t kInnerAnglePerStep{5u};
};

}  // namespace internal
/*! \endcond */

/*!
 * \brief A gyroscope in its gimbal: a ring that turns upright about a core, and
 *        a smaller one within it that turns about an axis of the first.
 *
 * The outer ring turns once in 5.12 s and the inner one in 2.05 s, so that the
 * picture is back at its start after 5.12 s, when the inner one has turned two
 * and a half times; a step each 40 ms. An animation for a Player. 4 bytes of
 * RAM. In flash Sine() with its table of 65 bytes, unless the sketch has it.
 */
class Gyroscope {
 public:
  /*!
   * \brief Makes the effect, which steps each `milliseconds_per_step`.
   *
   * \param[in] milliseconds_per_step The time of a step, its own 40 ms where
   *                                  left out; 0 for a step at each
   *                                  Player::Update() but the first.
   */
  explicit Gyroscope(uint16_t milliseconds_per_step =
                         internal::GyroscopeSettings::kMillisecondsPerStep);

  /*! \brief Turns both rings on. */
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
  uint8_t outer_{0u};
  uint8_t inner_{0u};
  uint16_t milliseconds_per_step_;
};

}  // namespace ledcube

#endif  // LEDCUBE_SRC_LEDCUBE_EFFECT_GYROSCOPE_H_
