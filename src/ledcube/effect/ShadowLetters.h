// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

/*!
 * \file
 * \brief ShadowLetters, a solid that shows another letter from each side.
 */

#ifndef LEDCUBE_SRC_LEDCUBE_EFFECT_SHADOWLETTERS_H_
#define LEDCUBE_SRC_LEDCUBE_EFFECT_SHADOWLETTERS_H_

#include <stdint.h>

#include "ledcube/Frame.h"

namespace ledcube {

/*! \cond */
namespace internal {

/*
 * The configuration of ShadowLetters: a value is changed here, and the class's
 * block and docs/effects.md with it. A static_assert checks the bound of each
 * value that has one, beside it, or in the source file where the bound needs
 * the constants of that file.
 */
struct ShadowLettersSettings {
  static constexpr uint16_t kMillisecondsPerStep{50u};
  // The steps a letter faces the front, and those of the turn to the next one.
  static constexpr uint8_t kStaySteps{40u};
  static constexpr uint8_t kTurnSteps{32u};
  static_assert(kTurnSteps > 0u, "a turn that takes time");
};

}  // namespace internal
/*! \endcond */

/*!
 * \brief A solid whose outline is a C, a U or a B, by the side it is seen from:
 *        it turns until each has faced the front.
 *
 * A letter faces the front, x 0, for 2 s and gives way to the next within
 * 1.6 s, as the solid makes a third of a turn about the diagonal of the cube,
 * 10.8 s for the three. An animation for a Player, a step each 50 ms. 4 bytes
 * of RAM; the letters, 24 bytes, in flash.
 */
class ShadowLetters {
 public:
  /*!
   * \brief Makes the effect, which steps each `milliseconds_per_step`.
   *
   * \param[in] milliseconds_per_step The time of a step, its own 50 ms where
   *                                  left out; 0 for a step at each
   *                                  Player::Update() but the first.
   */
  explicit ShadowLetters(
      uint16_t milliseconds_per_step =
          internal::ShadowLettersSettings::kMillisecondsPerStep);

  /*! \brief Lets the solid stand or turn on. */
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
  // The letter at the front, 0 to 2, and the steps since it came there.
  uint8_t letter_{0u};
  uint8_t step_{0u};
  uint16_t milliseconds_per_step_;
};

}  // namespace ledcube

#endif  // LEDCUBE_SRC_LEDCUBE_EFFECT_SHADOWLETTERS_H_
