// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

/*!
 * \file
 * \brief OrbitingBalls, three small balls that circle about one another.
 */

#ifndef LEDCUBE_SRC_LEDCUBE_EFFECT_ORBITINGBALLS_H_
#define LEDCUBE_SRC_LEDCUBE_EFFECT_ORBITINGBALLS_H_

#include <stdint.h>

#include "ledcube/Frame.h"

namespace ledcube {

/*! \cond */
namespace internal {

/*
 * The configuration of OrbitingBalls: a value is changed here, and the class's
 * block and docs/effects.md with it. A static_assert checks the bound of each
 * value that has one, beside it, or in the source file where the bound needs
 * the constants of that file.
 */
struct OrbitingBallsSettings {
  static constexpr uint16_t kMillisecondsPerStep{30u};
  // The part of a round they move on a step, in 256ths, and the times they
  // circle in it.
  static constexpr uint8_t kPhasePerStep{1u};
  static constexpr uint8_t kCirclesPerRound{4u};
};

}  // namespace internal
/*! \endcond */

/*!
 * \brief Three balls of 2 x 2 x 2 voxels that circle about one another round
 *        the middle of the cube, on a circle whose tilt turns.
 *
 * They lie a third of the circle apart and circle once each 1.92 s, while the
 * side on which the circle is highest goes round once each 7.68 s. An
 * animation for a Player. 3 bytes of RAM. In flash Sine() with its table of 65
 * bytes, unless the sketch has it.
 */
class OrbitingBalls {
 public:
  /*!
   * \brief Makes the effect, which steps each `milliseconds_per_step`.
   *
   * \param[in] milliseconds_per_step The time of a step, its own 30 ms where
   *                                  left out; 0 for a step at each
   *                                  Player::Update() but the first.
   */
  explicit OrbitingBalls(
      uint16_t milliseconds_per_step =
          internal::OrbitingBallsSettings::kMillisecondsPerStep);

  /*!
   * \brief Moves the balls on by a step.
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
  // The part of a round gone by, in 256ths.
  uint8_t phase_{0u};
  uint16_t milliseconds_per_step_;
};

}  // namespace ledcube

#endif  // LEDCUBE_SRC_LEDCUBE_EFFECT_ORBITINGBALLS_H_
