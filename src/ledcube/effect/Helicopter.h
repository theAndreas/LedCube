// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

/*!
 * \file
 * \brief Helicopter, a helicopter that takes off, turns and lands.
 */

#ifndef LEDCUBE_SRC_LEDCUBE_EFFECT_HELICOPTER_H_
#define LEDCUBE_SRC_LEDCUBE_EFFECT_HELICOPTER_H_

#include <stdint.h>

#include "ledcube/Frame.h"

namespace ledcube {

/*! \cond */
namespace internal {

/*
 * The configuration of Helicopter: a value is changed here, and the class's
 * block and docs/effects.md with it. A static_assert checks the bound of each
 * value that has one, beside it, or in the source file where the bound needs
 * the constants of that file.
 */
struct HelicopterSettings {
  static constexpr uint16_t kMillisecondsPerStep{40u};
  // The steps in which its rotor gathers speed on the ground, and in which it
  // runs down there; in which it climbs, and sinks; and in which it hovers.
  static constexpr uint8_t kSpinSteps{48u};
  static constexpr uint8_t kClimbSteps{48u};
  static constexpr uint8_t kHoverSteps{64u};
  static_assert((kSpinSteps > 0u) && (kClimbSteps > 0u) && (kHoverSteps > 0u),
                "a flight of all its parts");
  // The steps of a flight: as many as their counter counts, which begins anew.
  static constexpr uint16_t kStepsPerFlight{256u};
  static_assert(((2u * (kSpinSteps + kClimbSteps)) + kHoverSteps) ==
                    kStepsPerFlight,
                "a flight as long as the counter of its steps");
  static_assert(kHoverSteps < (kStepsPerFlight / 2u),
                "a turn whose parts fit 16 bits");
  // In 256ths of a turn: how far the rotor turns on a step at its full speed.
  static constexpr uint8_t kFullSpeed{26u};
};

}  // namespace internal
/*! \endcond */

/*!
 * \brief A helicopter that starts its rotor, takes off, turns once about itself
 *        while it hovers, and lands again.
 *
 * The rotor gathers speed within 1.92 s, up to a turn each 0.39 s, and runs
 * down as long on the ground. It climbs 4 voxels within 1.92 s, hovers for 2.56
 * s and sinks within 1.92 s: a flight takes 10.24 s, a step each 40 ms. An
 * animation for a Player. 4 bytes of RAM. In flash DrawLine() and Sine() with
 * its table of 65 bytes, unless the sketch has them.
 */
class Helicopter {
 public:
  /*!
   * \brief Makes the effect, which steps each `milliseconds_per_step`.
   *
   * \param[in] milliseconds_per_step The time of a step, its own 40 ms where
   *                                  left out; 0 for a step at each
   *                                  Player::Update() but the first.
   */
  explicit Helicopter(uint16_t milliseconds_per_step =
                          internal::HelicopterSettings::kMillisecondsPerStep);

  /*! \brief Turns the rotor on, and flies on. */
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
  uint8_t rotor_{0u};
  uint16_t milliseconds_per_step_;
};

}  // namespace ledcube

#endif  // LEDCUBE_SRC_LEDCUBE_EFFECT_HELICOPTER_H_
