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
 * block and the README with it. A static_assert checks the bound of each value
 * that has one, beside it, or in the source file where the bound needs the
 * constants of that file.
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
 * minute. An animation for a Player. A byte of RAM; a table of 21 bytes in
 * flash.
 */
class Heartbeat {
 public:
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

  /*! \brief Returns the time of a step, 40 ms. */
  static constexpr uint16_t GetMillisecondsPerStep() {
    return internal::HeartbeatSettings::kMillisecondsPerStep;
  }

 private:
  // The picture of the beat it shows, 0 to 20.
  uint8_t picture_{0u};
};

}  // namespace ledcube

#endif  // LEDCUBE_SRC_LEDCUBE_EFFECT_HEARTBEAT_H_
