// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

/*!
 * \file
 * \brief Parachutist, a parachutist who falls, opens the parachute and lands.
 */

#ifndef LEDCUBE_SRC_LEDCUBE_EFFECT_PARACHUTIST_H_
#define LEDCUBE_SRC_LEDCUBE_EFFECT_PARACHUTIST_H_

#include <stdint.h>

#include "ledcube/Frame.h"

namespace ledcube {

/*! \cond */
namespace internal {

/*
 * The configuration of Parachutist: a value is changed here, and the class's
 * block and docs/effects.md with it. A static_assert checks the bound of each
 * value that has one, beside it, or in the source file where the bound needs
 * the constants of that file.
 */
struct ParachutistSettings {
  static constexpr uint16_t kMillisecondsPerStep{50u};
  // The steps in which the parachutist falls freely; in which the parachute
  // opens; in which it sways down; and those on the ground, as it folds up.
  static constexpr uint8_t kFallSteps{64u};
  static constexpr uint8_t kOpenSteps{16u};
  static constexpr uint8_t kSwaySteps{128u};
  static constexpr uint8_t kGroundSteps{48u};
  static_assert((kOpenSteps > 0u) && (kGroundSteps > 0u),
                "a parachute that takes time to open and to fold up");
  // The steps of a round: as many as their counter counts, which begins anew.
  static constexpr uint16_t kStepsPerRound{256u};
  static_assert((kFallSteps + kOpenSteps + kSwaySteps + kGroundSteps) ==
                    kStepsPerRound,
                "a round as long as the counter of its steps");
  // The steps in which the air passes by a voxel on the fall, and below the
  // parachute.
  static constexpr uint8_t kFastAirSteps{1u};
  static constexpr uint8_t kSlowAirSteps{4u};
  static_assert((kFastAirSteps > 0u) && (kSlowAirSteps > 0u),
                "an air that is passed");
  // In 256ths of a turn: how far the swaying goes on on a step.
  static constexpr uint8_t kSwayPerStep{4u};
};

}  // namespace internal
/*! \endcond */

/*!
 * \brief A parachutist who falls through the air, opens the parachute, sways
 *        down under it and lands.
 *
 * The air is the streaks at the corners of the cube, which rush up on the fall,
 * for 3.2 s, and slowly after that. The parachute opens within 0.8 s and sways
 * twice from side to side within 6.4 s; then the ground is there, and the
 * parachute folds up within 2.4 s: 12.8 s in all, a step each 50 ms. An
 * animation for a Player. 3 bytes of RAM and a byte of padding on a processor
 * of 32 bits. In flash DrawCircle(), DrawLine() and Sine() with its table of 65
 * bytes, unless the sketch has them.
 */
class Parachutist {
 public:
  /*!
   * \brief Makes the effect, which steps each `milliseconds_per_step`.
   *
   * \param[in] milliseconds_per_step The time of a step, its own 50 ms where
   *                                  left out; 0 for a step at each
   *                                  Player::Update() but the first.
   */
  explicit Parachutist(uint16_t milliseconds_per_step =
                           internal::ParachutistSettings::kMillisecondsPerStep);

  /*! \brief Falls, opens the parachute, sways down or folds it up. */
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

#endif  // LEDCUBE_SRC_LEDCUBE_EFFECT_PARACHUTIST_H_
