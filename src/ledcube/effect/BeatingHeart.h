// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

/*!
 * \file
 * \brief BeatingHeart, a heart that beats and turns.
 */

#ifndef LEDCUBE_SRC_LEDCUBE_EFFECT_BEATINGHEART_H_
#define LEDCUBE_SRC_LEDCUBE_EFFECT_BEATINGHEART_H_

#include <stdint.h>

#include "ledcube/Frame.h"

namespace ledcube {

/*! \cond */
namespace internal {

/*
 * The configuration of BeatingHeart: a value is changed here, and the class's
 * block and docs/effects.md with it. A static_assert checks the bound of each
 * value that has one, beside it, or in the source file where the bound needs
 * the constants of that file.
 */
struct BeatingHeartSettings {
  static constexpr uint16_t kMillisecondsPerStep{60u};
  // The part of a turn it turns on a step, in 256ths.
  static constexpr uint8_t kTurnPerStep{2u};
};

// The steps from one double beat to the next.
constexpr uint8_t kStepsPerHeartbeat{16u};

// Whether the heart is large at `step`: at both beats of a double beat.
bool IsHeartLarge(uint8_t step);

}  // namespace internal
/*! \endcond */

/*!
 * \brief A heart that beats in a double beat, "ba-dum", and turns about the
 *        central axis.
 *
 * It is eight voxels wide and four thick at a beat, six wide between them; a
 * double beat each 0.96 s, a turn each 7.68 s, a step each 60 ms. Heartbeat
 * shows a sphere in its place. An animation for a Player. 3 bytes of RAM and a
 * table of 48 bytes in flash, beside Sine() with its table of 65 bytes, unless
 * the sketch has it.
 */
class BeatingHeart {
 public:
  /*!
   * \brief Makes the effect, which steps each `milliseconds_per_step`.
   *
   * \param[in] milliseconds_per_step The time of a step, its own 60 ms where
   *                                  left out; 0 for a step at each
   *                                  Player::Update() but the first.
   */
  explicit BeatingHeart(
      uint16_t milliseconds_per_step =
          internal::BeatingHeartSettings::kMillisecondsPerStep);

  /*!
   * \brief Moves the beat and the turn on by a step.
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
  // The steps gone by, which wrap around with the beat and the turn.
  uint8_t step_{0u};
  uint16_t milliseconds_per_step_;
};

}  // namespace ledcube

#endif  // LEDCUBE_SRC_LEDCUBE_EFFECT_BEATINGHEART_H_
