// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

/*!
 * \file
 * \brief Gyroid, a surface of winding channels that wanders through the cube.
 */

#ifndef LEDCUBE_SRC_LEDCUBE_EFFECT_GYROID_H_
#define LEDCUBE_SRC_LEDCUBE_EFFECT_GYROID_H_

#include <stdint.h>

#include "ledcube/Frame.h"

namespace ledcube {

/*! \cond */
namespace internal {

/*
 * The configuration of Gyroid: a value is changed here, and the class's block
 * and docs/effects.md with it. A static_assert checks the bound of each value
 * that has one, beside it, or in the source file where the bound needs the
 * constants of that file.
 */
struct GyroidSettings {
  static constexpr uint16_t kMillisecondsPerStep{40u};
  // The part of a round the surface wanders on a step, in 256ths.
  static constexpr uint8_t kPhasePerStep{1u};
  static_assert(kPhasePerStep > 0u, "a surface that wanders");
  // The angle from a voxel to the next, in 256ths of a turn: 24 for a gyroid
  // that repeats each 10.7 voxels.
  static constexpr uint8_t kAnglePerVoxel{24u};
  static_assert(kAnglePerVoxel > 0u, "a surface that bends");
  // How far from 0 the gyroid's equation may be where a voxel is lit, half of
  // 127 * 127 for 1: the larger, the thicker the surface.
  static constexpr uint16_t kThickness{2000u};
  static_assert(kThickness > 0u, "a surface to be seen");
};

}  // namespace internal
/*! \endcond */

/*!
 * \brief A gyroid that wanders through the cube: a surface without an edge or a
 *        straight line, which parts space into two winding channels.
 *
 * A voxel is lit where sin(x) cos(y) + sin(y) cos(z) + sin(z) cos(x) is near 0.
 * The surface keeps its shape and wanders along all three axes, twice as fast
 * along y as along x and three times along z, so that the cube shows another
 * part of it all the time, for a round of 10.24 s. An animation for a Player.
 * 3 bytes of RAM. In flash Sine() with its table of 65 bytes, unless the sketch
 * has it.
 */
class Gyroid {
 public:
  /*!
   * \brief Makes the effect, which steps each `milliseconds_per_step`.
   *
   * \param[in] milliseconds_per_step The time of a step, its own 40 ms where
   *                                  left out; 0 for a step at each
   *                                  Player::Update() but the first.
   */
  explicit Gyroid(uint16_t milliseconds_per_step =
                      internal::GyroidSettings::kMillisecondsPerStep);

  /*!
   * \brief Moves the surface on by a step.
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
  // The part of a round gone by, in 256ths.
  uint8_t phase_{0u};
  uint16_t milliseconds_per_step_;
};

}  // namespace ledcube

#endif  // LEDCUBE_SRC_LEDCUBE_EFFECT_GYROID_H_
