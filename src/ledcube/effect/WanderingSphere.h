// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

/*!
 * \file
 * \brief WanderingSphere, the shell of a sphere that circles through the cube,
 *        growing and shrinking.
 */

#ifndef LEDCUBE_SRC_LEDCUBE_EFFECT_WANDERINGSPHERE_H_
#define LEDCUBE_SRC_LEDCUBE_EFFECT_WANDERINGSPHERE_H_

#include <stdint.h>

#include "ledcube/Frame.h"

namespace ledcube {

/*! \cond */
namespace internal {

/*
 * The configuration of WanderingSphere: a value is changed here, and the
 * class's block and docs/effects.md with it. A static_assert checks the bound
 * of each value that has one, beside it, or in the source file where the bound
 * needs the constants of that file.
 */
struct WanderingSphereSettings {
  static constexpr uint16_t kMillisecondsPerStep{40u};
  // The angle it turns on a step, in 256ths of a turn.
  static constexpr uint8_t kAnglePerStep{4u};
  // How far its center lies from the axis, and its radius in the middle and how
  // far that swings, in half voxels.
  static constexpr uint8_t kFromTheAxis{4u};
  static constexpr uint8_t kRadius{5u};
  static constexpr uint8_t kSwing{2u};
  static_assert(kRadius >= (kSwing + 2u), "a shell has an inside");
};

}  // namespace internal
/*! \endcond */

/*!
 * \brief The shell of a sphere that circles about the central axis and grows
 *        and shrinks on its way.
 *
 * Its center goes round at 2 voxels from the axis, once each 2.6 s, while its
 * radius swings three times between 1.5 and 3.5 voxels; what lies beyond the
 * cube is left out. An animation for a Player. 3 bytes of RAM. In flash Sine()
 * with its table of 65 bytes, unless the sketch has it.
 */
class WanderingSphere {
 public:
  /*!
   * \brief Makes the effect, which steps each `milliseconds_per_step`.
   *
   * \param[in] milliseconds_per_step The time of a step, its own 40 ms where
   *                                  left out; 0 for a step at each
   *                                  Player::Update() but the first.
   */
  explicit WanderingSphere(
      uint16_t milliseconds_per_step =
          internal::WanderingSphereSettings::kMillisecondsPerStep);

  /*!
   * \brief Moves the sphere on by 4 of the 256ths of a turn.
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
  // The angle it has turned, in 256ths of a turn.
  uint8_t angle_{0u};
  uint16_t milliseconds_per_step_;
};

}  // namespace ledcube

#endif  // LEDCUBE_SRC_LEDCUBE_EFFECT_WANDERINGSPHERE_H_
