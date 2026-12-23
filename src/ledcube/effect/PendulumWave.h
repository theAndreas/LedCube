// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

/*!
 * \file
 * \brief PendulumWave, eight pendulums of slightly different paces.
 */

#ifndef LEDCUBE_SRC_LEDCUBE_EFFECT_PENDULUMWAVE_H_
#define LEDCUBE_SRC_LEDCUBE_EFFECT_PENDULUMWAVE_H_

#include <stdint.h>

#include "ledcube/Frame.h"

namespace ledcube {

/*! \cond */
namespace internal {

/*
 * The configuration of PendulumWave: a value is changed here, and the class's
 * block and the README with it. A static_assert checks the bound of each value
 * that has one, beside it, or in the source file where the bound needs the
 * constants of that file.
 */
struct PendulumWaveSettings {
  static constexpr uint16_t kMillisecondsPerStep{40u};
  // The swings of the slowest pendulum in a round; each next one swings once
  // more.
  static constexpr uint8_t kSlowestSwings{8u};
};

}  // namespace internal
/*! \endcond */

/*!
 * \brief Eight pendulums side by side, each swinging at a pace of its own, so
 *        that waves and patterns form among them and fall apart.
 *
 * The pendulum at x is the column at the y it has swung to, every layer, so
 * that it shows from every side: all are let go together from y 7, and the
 * one at x swings 8 + x times in a round of 256 steps, 10.24 s. Halfway
 * through they form two rows, and at the end of the round they are in line
 * again, where it is done. An animation for a Player. 4 bytes of RAM; in
 * flash Cosine() with its table of 65 bytes, unless the sketch has it.
 */
class PendulumWave {
 public:
  /*! \brief Makes the effect, which steps each 40 ms. */
  PendulumWave() = default;

  /*!
   * \brief Makes the effect, which steps each `milliseconds_per_step`.
   *
   * \param[in] milliseconds_per_step The time of a step; 0 for a step at each
   *                                  Player::Update() but the first.
   */
  explicit PendulumWave(uint16_t milliseconds_per_step);

  /*! \brief Swings the pendulums a step on; once done, they stay in line. */
  void Step();

  /*!
   * \brief Draws the pendulums on `frame`, which it darkens first.
   *
   * \param[in,out] frame The frame to draw on.
   */
  void Draw(Frame& frame) const;

  /*! \brief Returns whether they are in line again after a round. */
  bool IsDone() const { return done_; }

  /*! \brief Returns the time of a step, as it was made with. */
  uint16_t GetMillisecondsPerStep() const { return milliseconds_per_step_; }

 private:
  // The steps of the round so far, 0 to 255.
  uint8_t step_{0u};
  bool done_{false};
  uint16_t milliseconds_per_step_{
      internal::PendulumWaveSettings::kMillisecondsPerStep};
};

}  // namespace ledcube

#endif  // LEDCUBE_SRC_LEDCUBE_EFFECT_PENDULUMWAVE_H_
