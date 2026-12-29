// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

/*!
 * \file
 * \brief SolarEclipse, the moon that passes before the sun.
 */

#ifndef LEDCUBE_SRC_LEDCUBE_EFFECT_SOLARECLIPSE_H_
#define LEDCUBE_SRC_LEDCUBE_EFFECT_SOLARECLIPSE_H_

#include <stdint.h>

#include "ledcube/Frame.h"

namespace ledcube {

/*! \cond */
namespace internal {

/*
 * The configuration of SolarEclipse: a value is changed here, and the class's
 * block and docs/effects.md with it. A static_assert checks the bound of each
 * value that has one, beside it, or in the source file where the bound needs
 * the constants of that file.
 */
struct SolarEclipseSettings {
  static constexpr uint16_t kMillisecondsPerStep{50u};
  /*
   * The steps in which the moon waits beside the sun; in which it goes on
   * by half a voxel; and in which it stands before the middle of the sun.
   */
  static constexpr uint8_t kSunSteps{40u};
  static constexpr uint8_t kStepsPerHalfVoxel{6u};
  static constexpr uint8_t kTotalSteps{72u};
  static_assert(kStepsPerHalfVoxel > 0u, "a moon that takes time");
  // The steps in which the corona is large, and small again for as long.
  static constexpr uint8_t kCoronaSteps{9u};
  static_assert(kCoronaSteps > 0u, "a corona that flickers");
};

}  // namespace internal
/*! \endcond */

/*!
 * \brief A solar eclipse: the moon moves before the sun, bite by bite, until
 *        only the corona is left round it, and lets it go again.
 *
 * The moon is dark, and seen as what it hides, along y. It covers the sun
 * within 1.8 s; the corona flickers for 4.5 s, wider and narrower by turns, and
 * within 1.8 s more the sun is whole again. That shines for 4.7 s until the
 * next eclipse: 12.8 s in all, a step each 50 ms. An animation for a Player. 3
 * bytes of RAM and a byte of padding on a processor of 32 bits. In flash
 * DrawSphere() and DrawCircle(), unless the sketch has them.
 */
class SolarEclipse {
 public:
  /*!
   * \brief Makes the effect, which steps each `milliseconds_per_step`.
   *
   * \param[in] milliseconds_per_step The time of a step, its own 50 ms where
   *                                  left out; 0 for a step at each
   *                                  Player::Update() but the first.
   */
  explicit SolarEclipse(
      uint16_t milliseconds_per_step =
          internal::SolarEclipseSettings::kMillisecondsPerStep);

  /*! \brief Moves the moon on. */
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

#endif  // LEDCUBE_SRC_LEDCUBE_EFFECT_SOLARECLIPSE_H_
