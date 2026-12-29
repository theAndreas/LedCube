// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

/*!
 * \file
 * \brief Inchworm, a caterpillar that loops along the edge of the floor.
 */

#ifndef LEDCUBE_SRC_LEDCUBE_EFFECT_INCHWORM_H_
#define LEDCUBE_SRC_LEDCUBE_EFFECT_INCHWORM_H_

#include <stdint.h>

#include "ledcube/Frame.h"

namespace ledcube {

/*! \cond */
namespace internal {

/*
 * The configuration of Inchworm: a value is changed here, and the class's
 * block and docs/effects.md with it. A static_assert checks the bound of each
 * value that has one, beside it, or in the source file where the bound needs
 * the constants of that file.
 */
struct InchwormSettings {
  static constexpr uint16_t kMillisecondsPerStep{40u};
  // The steps it takes to draw its tail up to its head, and as many again to
  // reach out.
  static constexpr uint8_t kStepsPerPull{16u};
  static_assert(kStepsPerPull > 0u, "a caterpillar that moves");
};

}  // namespace internal
/*! \endcond */

/*!
 * \brief An inchworm, a caterpillar that loops along the edge of the floor.
 *
 * Its head holds on while its tail draws near, so that its back arches up to
 * the height of six voxels; then its tail holds on while its head reaches out
 * and it lies flat again. That takes 1.28 s and brings it on by 4 voxels, so
 * that it is round the floor in 7.7 s, a step each 40 ms. Its body is 2 voxels
 * wide and high. An animation for a Player. 4 bytes of RAM. In flash Sine()
 * with its table of 65 bytes, unless the sketch has it.
 */
class Inchworm {
 public:
  /*!
   * \brief Makes the effect, which steps each `milliseconds_per_step`.
   *
   * \param[in] milliseconds_per_step The time of a step, its own 40 ms where
   *                                  left out; 0 for a step at each
   *                                  Player::Update() but the first.
   */
  explicit Inchworm(uint16_t milliseconds_per_step =
                        internal::InchwormSettings::kMillisecondsPerStep);

  /*! \brief Draws its tail on, or reaches out with its head. */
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
  // Where its tail holds on along the edge, and the step of the loop it makes.
  uint8_t tail_{0u};
  uint8_t step_{0u};
  uint16_t milliseconds_per_step_;
};

}  // namespace ledcube

#endif  // LEDCUBE_SRC_LEDCUBE_EFFECT_INCHWORM_H_
