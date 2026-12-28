// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

/*!
 * \file
 * \brief DoublePendulum, a pendulum on a pendulum, with a trail.
 */

#ifndef LEDCUBE_SRC_LEDCUBE_EFFECT_DOUBLEPENDULUM_H_
#define LEDCUBE_SRC_LEDCUBE_EFFECT_DOUBLEPENDULUM_H_

#include <stdint.h>

#include "ledcube/Frame.h"
#include "ledcube/effect/Trail.h"

namespace ledcube {

/*! \cond */
namespace internal {

/*
 * The configuration of DoublePendulum: a value is changed here, and the class's
 * block and docs/effects.md with it. A static_assert checks the bound of each
 * value that has one, beside it, or in the source file where the bound needs
 * the constants of that file.
 */
struct DoublePendulumSettings {
  static constexpr uint16_t kMillisecondsPerStep{30u};
  // The places of the tip that its trail shows, a step apart each.
  static constexpr uint8_t kPoints{24u};
  // The steps after which the plane it swings in has turned by a 256th.
  static constexpr uint8_t kStepsPerTurn{4u};
  static_assert(kStepsPerTurn > 0u, "a plane that turns");
};

// An arm: its angle from straight down, in 65536ths of a turn, and how far it
// turns in a quarter of a step, in 16ths of that.
struct Arm {
  uint16_t angle;
  int16_t speed;
};

// The arm that hangs from the middle of the cube, and the one from its end.
struct Pendulum {
  Arm upper;
  Arm lower;
};

// `pendulum` a step later, its energy a little nearer to the one it is held at.
Pendulum Swung(Pendulum const& pendulum);

// The energy of `pendulum`, in kGravity: -3 of it hanging at rest, and 3 with
// both arms straight up.
int32_t EnergyOf(Pendulum const& pendulum);

// What gravity adds to the speed of an arm that lies flat in a quarter of a
// step.
constexpr int32_t kGravity{300};
// The energy it is held at: enough for both arms to turn over.
constexpr int32_t kEnergyHeld{(5 * kGravity) / 2};

}  // namespace internal
/*! \endcond */

/*!
 * \brief A pendulum that hangs on another one and swings with no rule to be
 *        seen, its tip with a trail behind it.
 *
 * Two arms of the same length and weight swing about the middle of the cube and
 * tumble over, so that the tip reaches the faces; it is never the same twice.
 * Where they start is by chance, from the generator that SeedEffects() seeds.
 * The motion is that of the double pendulum in fixed point, whose energy is
 * held where the arms still turn over, so that it never comes to rest. The
 * plane it swings in turns about the central axis, once each 31 s. The trail is
 * the last 24 places of the tip. A step each 30 ms. An animation for a Player.
 * 87 bytes of RAM. In flash Sine() with its table of 65 bytes, unless the
 * sketch has it.
 */
class DoublePendulum {
 public:
  /*!
   * \brief Makes the effect, which steps each `milliseconds_per_step`.
   *
   * \param[in] milliseconds_per_step The time of a step, its own 30 ms where
   *                                  left out; 0 for a step at each
   *                                  Player::Update() but the first.
   */
  explicit DoublePendulum(
      uint16_t milliseconds_per_step =
          internal::DoublePendulumSettings::kMillisecondsPerStep);

  /*!
   * \brief Lets the pendulum swing on by a step; the first draws by chance
   *        where it starts.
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
  internal::Pendulum pendulum_{};
  internal::Trail<internal::DoublePendulumSettings::kPoints> trail_{};
  // The steps gone by, which wrap around with the turn of the plane.
  uint16_t step_{0u};
  bool started_{false};
  uint16_t milliseconds_per_step_;
};

}  // namespace ledcube

#endif  // LEDCUBE_SRC_LEDCUBE_EFFECT_DOUBLEPENDULUM_H_
