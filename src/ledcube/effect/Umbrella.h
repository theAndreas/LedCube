// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

/*!
 * \file
 * \brief Umbrella, an umbrella that opens and closes.
 */

#ifndef LEDCUBE_SRC_LEDCUBE_EFFECT_UMBRELLA_H_
#define LEDCUBE_SRC_LEDCUBE_EFFECT_UMBRELLA_H_

#include <stdint.h>

#include "ledcube/Frame.h"

namespace ledcube {

/*! \cond */
namespace internal {

/*
 * The configuration of Umbrella: a value is changed here, and the class's
 * block and docs/effects.md with it. A static_assert checks the bound of each
 * value that has one, beside it, or in the source file where the bound needs
 * the constants of that file.
 */
struct UmbrellaSettings {
  static constexpr uint16_t kMillisecondsPerStep{40u};
  // How long it stays closed, opens, stays open and closes, one after another.
  static constexpr uint8_t kClosedSteps{24u};
  static constexpr uint8_t kMovingSteps{40u};
  static constexpr uint8_t kOpenSteps{128u};
  static_assert(kMovingSteps > 0u, "an umbrella that opens");
  // In 256ths of a turn: how far it turns on a step.
  static constexpr uint8_t kAnglePerStep{1u};
};

}  // namespace internal
/*! \endcond */

/*!
 * \brief An umbrella that opens, turns on its stick, and closes again.
 *
 * It stays closed for 0.96 s, opens within 1.6 s, stays open for 5.12 s and
 * closes within 1.6 s, while its eight ribs turn about the stick once in 10.24
 * s, a step each 40 ms. An animation for a Player. 4 bytes of RAM. In flash
 * DrawBox() and Sine() with its table of 65 bytes, unless the sketch has them.
 */
class Umbrella {
 public:
  /*!
   * \brief Makes the effect, which steps each `milliseconds_per_step`.
   *
   * \param[in] milliseconds_per_step The time of a step, its own 40 ms where
   *                                  left out; 0 for a step at each
   *                                  Player::Update() but the first.
   */
  explicit Umbrella(uint16_t milliseconds_per_step =
                        internal::UmbrellaSettings::kMillisecondsPerStep);

  /*! \brief Turns the umbrella on, and opens or closes it. */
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
  uint8_t angle_{0u};
  uint16_t milliseconds_per_step_;
};

}  // namespace ledcube

#endif  // LEDCUBE_SRC_LEDCUBE_EFFECT_UMBRELLA_H_
