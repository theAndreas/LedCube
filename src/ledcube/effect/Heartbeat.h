// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

/*!
 * \file
 * \brief Heartbeat, a sphere that pulses in a double beat.
 */

#ifndef LEDCUBE_SRC_LEDCUBE_EFFECT_HEARTBEAT_H_
#define LEDCUBE_SRC_LEDCUBE_EFFECT_HEARTBEAT_H_

#include <stdint.h>

#include "ledcube/Frame.h"

namespace ledcube {

/*! \cond */
namespace internal {

/*
 * The configuration of Heartbeat: a value is changed here, and the class's
 * block and docs/effects.md with it. A static_assert checks the bound of each
 * value that has one, beside it, or in the source file where the bound needs
 * the constants of that file.
 */
struct HeartbeatSettings {
  static constexpr uint16_t kMillisecondsPerStep{40u};
};

}  // namespace internal
/*! \endcond */

/*!
 * \brief The shell of a sphere about the center, as PulsingSphere's, that
 *        pulses in a double beat, "ba-dum", and rests.
 *
 * A strong beat to a radius of 7 half voxels, a weaker one to 6, then a rest
 * at 3, the eight voxels about the center: 20 steps, 0.8 s, 75 beats a
 * minute. An animation for a Player. 3 bytes of RAM; a table of 21 bytes in
 * flash.
 */
class Heartbeat {
 public:
  /*!
   * \brief Makes the effect, which steps each `milliseconds_per_step`.
   *
   * \param[in] milliseconds_per_step The time of a step, its own 40 ms where
   *                                  left out; 0 for a step at each
   *                                  Player::Update() but the first.
   */
  explicit Heartbeat(uint16_t milliseconds_per_step =
                         internal::HeartbeatSettings::kMillisecondsPerStep);

  /*! \brief Moves on to the next picture; once done, it stays at rest. */
  void Step();

  /*!
   * \brief Draws the shell on `frame`, which it darkens first.
   *
   * \param[in,out] frame The frame to draw on.
   */
  void Draw(Frame& frame) const;

  /*! \brief Returns whether it has come to the last picture of the beat. */
  bool IsDone() const;

  /*! \brief Returns the time of a step, as it was made with. */
  uint16_t GetMillisecondsPerStep() const { return milliseconds_per_step_; }

 private:
  // The picture of the beat it shows, 0 to 20.
  uint8_t picture_{0u};
  uint16_t milliseconds_per_step_;
};

}  // namespace ledcube

#endif  // LEDCUBE_SRC_LEDCUBE_EFFECT_HEARTBEAT_H_
