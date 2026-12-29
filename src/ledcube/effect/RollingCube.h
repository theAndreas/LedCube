// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

/*!
 * \file
 * \brief RollingCube, a cube that rolls over its edges.
 */

#ifndef LEDCUBE_SRC_LEDCUBE_EFFECT_ROLLINGCUBE_H_
#define LEDCUBE_SRC_LEDCUBE_EFFECT_ROLLINGCUBE_H_

#include <stdint.h>

#include "ledcube/Frame.h"

namespace ledcube {

/*! \cond */
namespace internal {

/*
 * The configuration of RollingCube: a value is changed here, and the class's
 * block and docs/effects.md with it. A static_assert checks the bound of each
 * value that has one, beside it, or in the source file where the bound needs
 * the constants of that file.
 */
struct RollingCubeSettings {
  static constexpr uint16_t kMillisecondsPerStep{40u};
  // The steps it takes to roll over an edge, and those it then lies still.
  static constexpr uint8_t kRollSteps{16u};
  static constexpr uint8_t kRestSteps{6u};
  static_assert(kRollSteps > 0u, "a cube that rolls");
};

}  // namespace internal
/*! \endcond */

/*!
 * \brief A cube of 4 x 4 x 4 voxels that rolls over the floor, over one of its
 *        edges after another.
 *
 * It tips over slowly at first and falls the faster, lies still for a moment,
 * and rolls on, along x or along y by chance, to the free quarter of the floor
 * beside it. A roll takes 640 ms, the rest 240 ms, a step 40 ms. Its chance is
 * from the generator that SeedEffects() seeds. An animation for a Player. 7
 * bytes of RAM. In flash Sine() with its table of 65 bytes, unless the sketch
 * has it.
 */
class RollingCube {
 public:
  /*!
   * \brief Makes the effect, which steps each `milliseconds_per_step`.
   *
   * \param[in] milliseconds_per_step The time of a step, its own 40 ms where
   *                                  left out; 0 for a step at each
   *                                  Player::Update() but the first.
   */
  explicit RollingCube(uint16_t milliseconds_per_step =
                           internal::RollingCubeSettings::kMillisecondsPerStep);

  /*!
   * \brief Tips the cube on, or lets it lie; at the end of the rest, picks the
   *        way it rolls next.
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
  // Its lowest corner, at 0 or 4 along x and y, before the roll.
  Voxel corner_{0u, 0u, 0u};
  bool is_along_x_{true};
  uint8_t step_{0u};
  uint16_t milliseconds_per_step_;
};

}  // namespace ledcube

#endif  // LEDCUBE_SRC_LEDCUBE_EFFECT_ROLLINGCUBE_H_
