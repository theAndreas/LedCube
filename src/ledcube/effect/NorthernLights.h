// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

/*!
 * \file
 * \brief NorthernLights, curtains of light that fold and drift.
 */

#ifndef LEDCUBE_SRC_LEDCUBE_EFFECT_NORTHERNLIGHTS_H_
#define LEDCUBE_SRC_LEDCUBE_EFFECT_NORTHERNLIGHTS_H_

#include <stdint.h>

#include "ledcube/Frame.h"

namespace ledcube {

/*! \cond */
namespace internal {

/*
 * The configuration of NorthernLights: a value is changed here, and the class's
 * block and docs/effects.md with it. A static_assert checks the bound of each
 * value that has one, beside it, or in the source file where the bound needs
 * the constants of that file.
 */
struct NorthernLightsSettings {
  static constexpr uint16_t kMillisecondsPerStep{60u};
  // In 256ths of a turn: how far the folds go on on a step.
  static constexpr uint8_t kAnglePerStep{1u};
  // How much faster the rays run along the curtains than the folds.
  static constexpr uint8_t kRaySpeed{3u};
};

}  // namespace internal
/*! \endcond */

/*!
 * \brief Northern lights: two curtains of upright rays that fold and drift
 *        across the sky, one behind the other.
 *
 * The rays reach higher and lower as light runs along the curtains. The folds
 * are back at their start after 15.4 s, a step each 60 ms. An animation for a
 * Player. 3 bytes of RAM and a byte of padding on a processor of 32 bits. In
 * flash Sine() with its table of 65 bytes, unless the sketch has it.
 */
class NorthernLights {
 public:
  /*!
   * \brief Makes the effect, which steps each `milliseconds_per_step`.
   *
   * \param[in] milliseconds_per_step The time of a step, its own 60 ms where
   *                                  left out; 0 for a step at each
   *                                  Player::Update() but the first.
   */
  explicit NorthernLights(
      uint16_t milliseconds_per_step =
          internal::NorthernLightsSettings::kMillisecondsPerStep);

  /*! \brief Lets the folds and the rays drift on. */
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
  uint8_t angle_{0u};
  uint16_t milliseconds_per_step_;
};

}  // namespace ledcube

#endif  // LEDCUBE_SRC_LEDCUBE_EFFECT_NORTHERNLIGHTS_H_
