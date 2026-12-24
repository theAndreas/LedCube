// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

/*!
 * \file
 * \brief SidewaysWave, an upright curtain that waves sideways.
 */

#ifndef LEDCUBE_SRC_LEDCUBE_EFFECT_SIDEWAYSWAVE_H_
#define LEDCUBE_SRC_LEDCUBE_EFFECT_SIDEWAYSWAVE_H_

#include <stdint.h>

#include "ledcube/Frame.h"

namespace ledcube {

/*! \cond */
namespace internal {

/*
 * The configuration of SidewaysWave: a value is changed here, and the class's
 * block and docs/effects.md with it. A static_assert checks the bound of each
 * value that has one, beside it, or in the source file where the bound needs
 * the constants of that file.
 */
struct SidewaysWaveSettings {
  static constexpr uint16_t kMillisecondsPerStep{30u};
  // The part of a wave from a column to the next, and that it moves on a step,
  // in 256ths.
  static constexpr uint8_t kPhasePerVoxel{16u};
  static constexpr uint8_t kPhasePerStep{4u};
};

}  // namespace internal
/*! \endcond */

/*!
 * \brief An upright curtain across the cube along x that waves sideways, along
 *        y.
 *
 * Each column along x stands at the y of Sine(), half a wave across the cube,
 * the same from the bottom to the top. A wave passes each 1.9 s. An animation
 * for a Player. 3 bytes of RAM. In flash Sine() with its table of 65 bytes,
 * unless the sketch has it.
 */
class SidewaysWave {
 public:
  /*!
   * \brief Makes the effect, which steps each `milliseconds_per_step`.
   *
   * \param[in] milliseconds_per_step The time of a step, its own 30 ms where
   *                                  left out; 0 for a step at each
   *                                  Player::Update() but the first.
   */
  explicit SidewaysWave(
      uint16_t milliseconds_per_step =
          internal::SidewaysWaveSettings::kMillisecondsPerStep);

  /*!
   * \brief Moves the wave on by a step.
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
  // The part of a wave gone by, in 256ths.
  uint8_t phase_{0u};
  uint16_t milliseconds_per_step_;
};

}  // namespace ledcube

#endif  // LEDCUBE_SRC_LEDCUBE_EFFECT_SIDEWAYSWAVE_H_
