// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

/*!
 * \file
 * \brief Lift, a cabin that goes from floor to floor.
 */

#ifndef LEDCUBE_SRC_LEDCUBE_EFFECT_LIFT_H_
#define LEDCUBE_SRC_LEDCUBE_EFFECT_LIFT_H_

#include <stdint.h>

#include "ledcube/Frame.h"

namespace ledcube {

/*! \cond */
namespace internal {

/*
 * The configuration of Lift: a value is changed here, and the class's
 * block and docs/effects.md with it. A static_assert checks the bound of each
 * value that has one, beside it, or in the source file where the bound needs
 * the constants of that file.
 */
struct LiftSettings {
  static constexpr uint16_t kMillisecondsPerStep{50u};
  // The steps in which the door opens, or closes; in which a passenger walks
  // out, or in; and in which the cabin goes to the next floor.
  static constexpr uint8_t kDoorSteps{8u};
  static constexpr uint8_t kWalkSteps{16u};
  static constexpr uint8_t kRideSteps{16u};
  static_assert((kWalkSteps > 0u) && (kRideSteps > 0u),
                "a passenger and a cabin that take time");
  // The steps of a round: as many as their counter counts, which begins anew.
  static constexpr uint16_t kStepsPerRound{256u};
};

}  // namespace internal
/*! \endcond */

/*!
 * \brief A lift: a cabin on its cable goes up over three floors and down again;
 *        at each its door opens, a passenger walks out and the next one in.
 *
 * It stops for 2.4 s: the door is open for 2 s of these, and each passenger
 * walks for 0.8 s. The cabin goes to the next floor within 0.8 s, so that a
 * round over the floors takes 12.8 s, a step each 50 ms. An animation for a
 * Player. 3 bytes of RAM and a byte of padding on a processor of 32 bits. In
 * flash DrawBox(), unless the sketch has it.
 */
class Lift {
 public:
  /*!
   * \brief Makes the effect, which steps each `milliseconds_per_step`.
   *
   * \param[in] milliseconds_per_step The time of a step, its own 50 ms where
   *                                  left out; 0 for a step at each
   *                                  Player::Update() but the first.
   */
  explicit Lift(uint16_t milliseconds_per_step =
                    internal::LiftSettings::kMillisecondsPerStep);

  /*! \brief Moves the cabin, its door or a passenger on. */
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

#endif  // LEDCUBE_SRC_LEDCUBE_EFFECT_LIFT_H_
