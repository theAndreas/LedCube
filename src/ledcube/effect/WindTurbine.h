// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

/*!
 * \file
 * \brief WindTurbine, a wind turbine that turns into the wind.
 */

#ifndef LEDCUBE_SRC_LEDCUBE_EFFECT_WINDTURBINE_H_
#define LEDCUBE_SRC_LEDCUBE_EFFECT_WINDTURBINE_H_

#include <stdint.h>

#include "ledcube/Frame.h"

namespace ledcube {

/*! \cond */
namespace internal {

/*
 * The configuration of WindTurbine: a value is changed here, and the class's
 * block and docs/effects.md with it. A static_assert checks the bound of each
 * value that has one, beside it, or in the source file where the bound needs
 * the constants of that file.
 */
struct WindTurbineSettings {
  static constexpr uint16_t kMillisecondsPerStep{30u};
  // The steps until the wind changes.
  static constexpr uint8_t kStepsPerWind{160u};
  static_assert(kStepsPerWind > 0u, "a wind that changes");
  // The strengths of the wind, from 0, a calm, to one less. The rotor turns by
  // as many 256ths of a turn a step as the wind is strong.
  static constexpr uint8_t kStrengths{9u};
  static constexpr uint8_t kMostStrengths{43u};
  static_assert((kStrengths > 0u) && (kStrengths <= kMostStrengths),
                "blades that turn by less than half their spacing a step");
  static constexpr uint8_t kFirstStrength{5u};
  // By how much the rotor's speed nears that of the wind on a step, in 256ths
  // of a strength, of which it takes a whole number of steps.
  static constexpr uint16_t kSpeedPerStep{16u};
  static constexpr uint16_t kSpeedPerStrength{256u};
  static_assert((kSpeedPerStep > 0u) &&
                    ((kSpeedPerStrength % kSpeedPerStep) == 0u),
                "a speed that meets the wind's");
};

}  // namespace internal
/*! \endcond */

/*!
 * \brief A wind turbine: a rotor of three blades on a tower, which turns into
 *        the wind and runs as fast as it blows.
 *
 * Each 4.8 s the wind changes its strength and its direction by chance, a calm
 * among them. The rotor gathers speed or runs down slowly, at the most a turn
 * each 0.96 s, and its head turns to the wind the shorter way, a step each 30
 * ms. Its chance is from the generator that SeedEffects() seeds. An animation
 * for a Player. 10 bytes of RAM. In flash Sine() with its table of 65 bytes,
 * unless the sketch has it.
 */
class WindTurbine {
 public:
  /*!
   * \brief Makes the effect, which steps each `milliseconds_per_step`.
   *
   * \param[in] milliseconds_per_step The time of a step, its own 30 ms where
   *                                  left out; 0 for a step at each
   *                                  Player::Update() but the first.
   */
  explicit WindTurbine(uint16_t milliseconds_per_step =
                           internal::WindTurbineSettings::kMillisecondsPerStep);

  /*! \brief Turns the rotor on, and it and its head toward the wind. */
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
  // The angles of the rotor and its speed, in 256ths of a 256th of a turn.
  uint16_t rotor_{0u};
  uint16_t speed_{0u};
  uint8_t strength_{internal::WindTurbineSettings::kFirstStrength};
  // Where the head points, and where the wind comes from.
  uint8_t heading_{0u};
  uint8_t wind_{0u};
  uint8_t step_{0u};
  uint16_t milliseconds_per_step_;
};

}  // namespace ledcube

#endif  // LEDCUBE_SRC_LEDCUBE_EFFECT_WINDTURBINE_H_
