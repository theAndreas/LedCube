// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

/*!
 * \file
 * \brief SpinningTop, a top that spins, wobbles and falls over.
 */

#ifndef LEDCUBE_SRC_LEDCUBE_EFFECT_SPINNINGTOP_H_
#define LEDCUBE_SRC_LEDCUBE_EFFECT_SPINNINGTOP_H_

#include <stdint.h>

#include "ledcube/Frame.h"

namespace ledcube {

/*! \cond */
namespace internal {

/*
 * The configuration of SpinningTop: a value is changed here, and the class's
 * block and docs/effects.md with it. A static_assert checks the bound of each
 * value that has one, beside it, or in the source file where the bound needs
 * the constants of that file.
 */
struct SpinningTopSettings {
  static constexpr uint16_t kMillisecondsPerStep{40u};
  // The steps it spins upright, wobbles ever more, falls over, lies still, and
  // is set upright and spun again.
  static constexpr uint8_t kUprightSteps{75u};
  static constexpr uint8_t kWobblingSteps{125u};
  static constexpr uint8_t kFallingSteps{15u};
  static constexpr uint8_t kLyingSteps{25u};
  static constexpr uint8_t kRisingSteps{10u};
  static_assert(kWobblingSteps > 0u, "a tilt that grows");
  static_assert(kFallingSteps > 0u, "a tilt that grows on");
  static_assert(kRisingSteps > 0u, "a tilt that goes back");
  // How far its rim is seen to turn in a step, upright, wobbling and falling,
  // and the side it leans to with it, in 256ths of a turn.
  static constexpr uint8_t kUprightSpin{23u};
  static constexpr uint8_t kWobblingSpin{17u};
  static constexpr uint8_t kFallingSpin{9u};
  static constexpr uint8_t kLeanTurn{6u};
  static_assert(kLeanTurn <= kWobblingSpin, "a top that spins on as it leans");
  static_assert(kLeanTurn <= kFallingSpin, "a top that spins on as it falls");
  // The tilt at the end of the wobble, in 256ths of a turn.
  static constexpr uint8_t kMostWobble{14u};
};

constexpr uint8_t kTopWobbles{SpinningTopSettings::kUprightSteps};
constexpr uint8_t kTopFalls{kTopWobbles + SpinningTopSettings::kWobblingSteps};
constexpr uint8_t kTopLies{kTopFalls + SpinningTopSettings::kFallingSteps};
constexpr uint8_t kTopRises{kTopLies + SpinningTopSettings::kLyingSteps};
constexpr uint8_t kTopSteps{kTopRises + SpinningTopSettings::kRisingSteps};

}  // namespace internal
/*! \endcond */

/*!
 * \brief A top that spins on its tip, begins to wobble, falls over and is spun
 *        again.
 *
 * Its rim has two gaps, so that it is seen to spin. For 3 s it stands upright;
 * then it leans, its stem goes round, ever wider for 5 s, while it spins
 * slower, until it falls over on its rim. It lies still for a second, and is
 * set upright and spun again. A round takes 10 s, a step 40 ms. An animation
 * for a Player. 5 bytes of RAM. In flash Sine() with its table of 65 bytes,
 * unless the sketch has it.
 */
class SpinningTop {
 public:
  /*!
   * \brief Makes the effect, which steps each `milliseconds_per_step`.
   *
   * \param[in] milliseconds_per_step The time of a step, its own 40 ms where
   *                                  left out; 0 for a step at each
   *                                  Player::Update() but the first.
   */
  explicit SpinningTop(uint16_t milliseconds_per_step =
                           internal::SpinningTopSettings::kMillisecondsPerStep);

  /*!
   * \brief Lets the top spin on by a step.
   */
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
  // The step of the round.
  uint8_t step_{0u};
  // How far it has turned about its stem, and the side it leans to.
  uint8_t spin_{0u};
  uint8_t side_{0u};
  uint16_t milliseconds_per_step_;
};

}  // namespace ledcube

#endif  // LEDCUBE_SRC_LEDCUBE_EFFECT_SPINNINGTOP_H_
