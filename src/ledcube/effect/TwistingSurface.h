// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

/*!
 * \file
 * \brief TwistingSurface, a surface of lines that twists as it waves.
 */

#ifndef LEDCUBE_SRC_LEDCUBE_EFFECT_TWISTINGSURFACE_H_
#define LEDCUBE_SRC_LEDCUBE_EFFECT_TWISTINGSURFACE_H_

#include <stdint.h>

#include "ledcube/Frame.h"

namespace ledcube {

/*! \cond */
namespace internal {

/*
 * The configuration of TwistingSurface: a value is changed here, and the
 * class's block and docs/effects.md with it. A static_assert checks the bound
 * of each value that has one, beside it, or in the source file where the bound
 * needs the constants of that file.
 */
struct TwistingSurfaceSettings {
  static constexpr uint16_t kMillisecondsPerStep{40u};
  // The part of a round it moves on a step, in 256ths.
  static constexpr uint8_t kPhasePerStep{1u};
  // The times the ends of the lines swing up and down in a round: where the
  // two differ, they swing apart.
  static constexpr uint8_t kSwingsOnTheLeft{3u};
  static constexpr uint8_t kSwingsOnTheRight{4u};
  // How far a line's swing is ahead of that of the line before it, in 256ths.
  static constexpr uint8_t kPhasePerLine{16u};
};

}  // namespace internal
/*! \endcond */

/*!
 * \brief A surface of eight lines across the cube, whose ends on the left and
 *        on the right swing up and down apart, so that it twists as it waves.
 *
 * The lines lie one behind another, each from the left face to the right as
 * seen from the front. In a round of 10.24 s their left ends swing three times
 * and their right ends four times: it starts as a level wave, is twisted the
 * most after half a round, and is level again after one. An animation for a
 * Player. 3 bytes of RAM. In flash Sine() with its table of 65 bytes, unless
 * the sketch has it.
 */
class TwistingSurface {
 public:
  /*!
   * \brief Makes the effect, which steps each `milliseconds_per_step`.
   *
   * \param[in] milliseconds_per_step The time of a step, its own 40 ms where
   *                                  left out; 0 for a step at each
   *                                  Player::Update() but the first.
   */
  explicit TwistingSurface(
      uint16_t milliseconds_per_step =
          internal::TwistingSurfaceSettings::kMillisecondsPerStep);

  /*!
   * \brief Swings the ends of the lines on by a step.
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

#endif  // LEDCUBE_SRC_LEDCUBE_EFFECT_TWISTINGSURFACE_H_
