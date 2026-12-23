// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

/*!
 * \file
 * \brief CosineSurface, a surface that undulates as cos(x) + cos(y).
 */

#ifndef LEDCUBE_SRC_LEDCUBE_EFFECT_COSINESURFACE_H_
#define LEDCUBE_SRC_LEDCUBE_EFFECT_COSINESURFACE_H_

#include <stdint.h>

#include "ledcube/Frame.h"

namespace ledcube {

/*! \cond */
namespace internal {

/*
 * The configuration of CosineSurface: a value is changed here, and the class's
 * block and the README with it. A static_assert checks the bound of each value
 * that has one, beside it, or in the source file where the bound needs the
 * constants of that file.
 */
struct CosineSurfaceSettings {
  static constexpr uint16_t kMillisecondsPerStep{20u};
  // The angle the wave moves on a step, in 256ths of a turn.
  static constexpr uint8_t kPhasePerStep{4u};
  // A wave across the cube: 8 voxels, a turn of 256.
  static constexpr uint8_t kAnglePerVoxel{32u};
};

}  // namespace internal
/*! \endcond */

/*!
 * \brief A surface of one voxel in each column, at the height of cos(x + phase)
 *        + cos(y + phase), a wave across the cube along each axis, which moves
 *        on with the phase.
 *
 * The heights run from the bottom, where both cosines are -1, to the top,
 * where both are 1, rounded to the nearest layer. The wave moves a turn each
 * 1.28 s. An animation for a Player. 3 bytes of RAM; in flash Cosine() with its
 * table, unless the sketch has it already.
 */
class CosineSurface {
 public:
  /*! \brief Makes the effect, which steps each 20 ms. */
  CosineSurface() = default;

  /*!
   * \brief Makes the effect, which steps each `milliseconds_per_step`.
   *
   * \param[in] milliseconds_per_step The time of a step; 0 for a step at each
   *                                  Player::Update() but the first.
   */
  explicit CosineSurface(uint16_t milliseconds_per_step);

  /*! \brief Moves the phase on by 4 of the 256ths of a turn. */
  void Step();

  /*!
   * \brief Draws the surface on `frame`, which it darkens first.
   *
   * \param[in,out] frame The frame to draw on.
   */
  void Draw(Frame& frame) const;

  /*! \brief Returns false: a surface runs on and on. */
  static constexpr bool IsDone() { return false; }

  /*! \brief Returns the time of a step, as it was made with. */
  uint16_t GetMillisecondsPerStep() const { return milliseconds_per_step_; }

 private:
  // The angle at the corner of x 0 and y 0, in 256ths of a turn.
  uint8_t phase_{0u};
  uint16_t milliseconds_per_step_{
      internal::CosineSurfaceSettings::kMillisecondsPerStep};
};

}  // namespace ledcube

#endif  // LEDCUBE_SRC_LEDCUBE_EFFECT_COSINESURFACE_H_
