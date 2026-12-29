// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

/*!
 * \file
 * \brief MoonPhases, a moon that waxes and wanes among stars.
 */

#ifndef LEDCUBE_SRC_LEDCUBE_EFFECT_MOONPHASES_H_
#define LEDCUBE_SRC_LEDCUBE_EFFECT_MOONPHASES_H_

#include <stdint.h>

#include "ledcube/Frame.h"

namespace ledcube {

/*! \cond */
namespace internal {

/*
 * The configuration of MoonPhases: a value is changed here, and the class's
 * block and docs/effects.md with it. A static_assert checks the bound of each
 * value that has one, beside it, or in the source file where the bound needs
 * the constants of that file.
 */
struct MoonPhasesSettings {
  static constexpr uint16_t kMillisecondsPerStep{80u};
  // In 256ths of a month: how far the moon goes on on a step.
  static constexpr uint8_t kAnglePerStep{2u};
  // The steps a star is out before the next.
  static constexpr uint8_t kStepsPerStar{6u};
  static_assert(kStepsPerStar > 0u, "stars that twinkle");
};

}  // namespace internal
/*! \endcond */

/*!
 * \brief The phases of the moon: a ball that waxes from the right to the full
 *        moon and wanes from there on, seen from the front, among stars.
 *
 * A month takes 10.24 s, a step each 80 ms. The stars are the corners of the
 * cube, of which one is out at a time. An animation for a Player. 4 bytes of
 * RAM. In flash Sine() with its table of 65 bytes, unless the sketch has it.
 */
class MoonPhases {
 public:
  /*!
   * \brief Makes the effect, which steps each `milliseconds_per_step`.
   *
   * \param[in] milliseconds_per_step The time of a step, its own 80 ms where
   *                                  left out; 0 for a step at each
   *                                  Player::Update() but the first.
   */
  explicit MoonPhases(uint16_t milliseconds_per_step =
                          internal::MoonPhasesSettings::kMillisecondsPerStep);

  /*! \brief Lets the moon go on, and the stars twinkle. */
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
  // How far the month is, in 256ths, from the new moon on.
  uint8_t month_{0u};
  uint8_t star_step_{0u};
  uint16_t milliseconds_per_step_;
};

}  // namespace ledcube

#endif  // LEDCUBE_SRC_LEDCUBE_EFFECT_MOONPHASES_H_
