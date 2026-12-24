// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

/*!
 * \file
 * \brief SineWave, a wave that runs out from the cube's central axis.
 */

#ifndef LEDCUBE_SRC_LEDCUBE_EFFECT_SINEWAVE_H_
#define LEDCUBE_SRC_LEDCUBE_EFFECT_SINEWAVE_H_

#include <stdint.h>

#include "ledcube/Frame.h"

namespace ledcube {

/*! \cond */
namespace internal {

/*
 * The configuration of SineWave: a value is changed here, and the class's block
 * and docs/effects.md with it. A static_assert checks the bound of each value
 * that has one, beside it, or in the source file where the bound needs the
 * constants of that file.
 */
struct SineWaveSettings {
  // 256 steps of the phase, a turn, each 1024 ms.
  static constexpr uint16_t kMillisecondsPerStep{4u};
};

}  // namespace internal
/*! \endcond */

/*!
 * \brief A sine wave that runs out from the cube's central axis, as a surface
 *        of one voxel in each column.
 *
 * Each column lights the voxel at the height of the wave there, so that the
 * crests move outward, 4 voxels apart, a wave each 1024 ms. An animation for
 * a Player:
 *
 * \code{.cpp}
 * ledcube::Player<ledcube::SineWave> player;
 *
 * void setup() {
 *   // ... cube.Begin() and cube.Start(), as the README shows
 *   player.Start<ledcube::SineWave>();
 * }
 * \endcode
 *
 * It takes 3 bytes of RAM. In flash it takes a table of distances of 16
 * bytes, and Sine() with its table of 65 bytes, unless the sketch has them
 * already.
 */
class SineWave {
 public:
  /*!
   * \brief Makes the effect, which steps each `milliseconds_per_step`.
   *
   * \param[in] milliseconds_per_step The time of a step, its own 4 ms where
   *                                  left out; 0 for a step at each
   *                                  Player::Update() but the first.
   */
  explicit SineWave(uint16_t milliseconds_per_step =
                        internal::SineWaveSettings::kMillisecondsPerStep);

  /*! \brief Moves the wave on by a 256th of a turn. */
  void Step();

  /*!
   * \brief Draws the wave on `frame`, which it darkens first.
   *
   * \param[in,out] frame The frame to draw on.
   */
  void Draw(Frame& frame) const;

  /*! \brief Returns false: a wave runs on and on. */
  static constexpr bool IsDone() { return false; }

  /*! \brief Returns the time of a step, as it was made with. */
  uint16_t GetMillisecondsPerStep() const { return milliseconds_per_step_; }

 private:
  // The angle of the wave at the central axis, in 256ths of a turn.
  uint8_t phase_{0u};
  uint16_t milliseconds_per_step_;
};

}  // namespace ledcube

#endif  // LEDCUBE_SRC_LEDCUBE_EFFECT_SINEWAVE_H_
