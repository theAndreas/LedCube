// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

/*!
 * \file
 * \brief RocketLaunch, a rocket that lifts off and flies past the stars.
 */

#ifndef LEDCUBE_SRC_LEDCUBE_EFFECT_ROCKETLAUNCH_H_
#define LEDCUBE_SRC_LEDCUBE_EFFECT_ROCKETLAUNCH_H_

#include <stdint.h>

#include "ledcube/Frame.h"
#include "ledcube/effect/Drops.h"

namespace ledcube {

/*! \cond */
namespace internal {

/*
 * The configuration of RocketLaunch: a value is changed here, and the class's
 * block and docs/effects.md with it. A static_assert checks the bound of each
 * value that has one, beside it, or in the source file where the bound needs
 * the constants of that file.
 */
struct RocketLaunchSettings {
  static constexpr uint16_t kMillisecondsPerStep{50u};
  // The steps of each of the three counts before the engine starts, those it
  // burns on the ground, and those the rocket flies among the stars.
  static constexpr uint8_t kStepsPerCount{20u};
  static constexpr uint8_t kBurningSteps{20u};
  static constexpr uint8_t kFlightSteps{100u};
};

constexpr uint8_t kCounts{3u};
// The steps it takes to rise to where it flies, and to leave from there.
constexpr uint8_t kRisingSteps{16u};
constexpr uint8_t kLeavingSteps{20u};

// The steps at which the engine starts, it lifts off, it is among the stars,
// and it leaves them, and those of the whole.
constexpr uint8_t kIgnition{kCounts * RocketLaunchSettings::kStepsPerCount};
constexpr uint8_t kLiftOff{kIgnition + RocketLaunchSettings::kBurningSteps};
constexpr uint8_t kAmongStars{kLiftOff + kRisingSteps};
constexpr uint8_t kLeaving{kAmongStars + RocketLaunchSettings::kFlightSteps};
constexpr uint8_t kRocketSteps{kLeaving + kLeavingSteps};

}  // namespace internal
/*! \endcond */

/*!
 * \brief A rocket that is counted down, lifts off and flies among the stars.
 *
 * It stands on its fins amid three rings, which go out one after another, a
 * second each. Then the engine burns for a second, and smoke spreads on the
 * ground; the rocket rises, and for 5 s stars fall past it, until it leaves
 * through the top. It is done after 10.8 s, a step each 50 ms. The smoke and
 * the stars are by chance, from the generator that SeedEffects() seeds. An
 * animation for a Player. 29 bytes of RAM. In flash Sine() with its table of 65
 * bytes, unless the sketch has it.
 */
class RocketLaunch {
 public:
  /*!
   * \brief Makes the effect, which steps each `milliseconds_per_step`.
   *
   * \param[in] milliseconds_per_step The time of a step, its own 50 ms where
   *                                  left out; 0 for a step at each
   *                                  Player::Update() but the first.
   */
  explicit RocketLaunch(
      uint16_t milliseconds_per_step =
          internal::RocketLaunchSettings::kMillisecondsPerStep);

  /*!
   * \brief Moves it on by a step; the first draws by chance how the smoke
   *        spreads. Once done, changes nothing.
   */
  void Step();

  /*!
   * \brief Draws the effect on `frame`, whose voxels it darkens first.
   *
   * \param[in,out] frame The frame to draw on.
   */
  void Draw(Frame& frame) const;

  /*! \brief Returns whether the rocket has left the cube. */
  bool IsDone() const { return step_ == internal::kRocketSteps; }

  /*! \brief Returns the time of a step, as it was made with. */
  uint16_t GetMillisecondsPerStep() const { return milliseconds_per_step_; }

 private:
  uint8_t step_{0u};
  // The angle of the first puff of smoke, and with it of all the others.
  uint8_t turn_{0u};
  internal::Drops stars_{};
  uint16_t milliseconds_per_step_;
};

}  // namespace ledcube

#endif  // LEDCUBE_SRC_LEDCUBE_EFFECT_ROCKETLAUNCH_H_
