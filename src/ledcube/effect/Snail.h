// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

/*!
 * \file
 * \brief Snail, a snail that creeps, and draws itself into its shell.
 */

#ifndef LEDCUBE_SRC_LEDCUBE_EFFECT_SNAIL_H_
#define LEDCUBE_SRC_LEDCUBE_EFFECT_SNAIL_H_

#include <stdint.h>

#include "ledcube/Frame.h"

namespace ledcube {

/*! \cond */
namespace internal {

/*
 * The configuration of Snail: a value is changed here, and the class's
 * block and docs/effects.md with it. A static_assert checks the bound of each
 * value that has one, beside it, or in the source file where the bound needs
 * the constants of that file.
 */
struct SnailSettings {
  static constexpr uint16_t kMillisecondsPerStep{60u};
  // The steps in which the snail creeps by a voxel, and how many it creeps
  // before it takes fright.
  static constexpr uint8_t kStepsPerVoxel{8u};
  static constexpr uint8_t kVoxels{16u};
  static_assert(kStepsPerVoxel > 0u, "a snail that takes time");
  // The steps in which it draws in one part of itself; hides; stretches out one
  // part again; and waits before it creeps on.
  static constexpr uint8_t kDrawInSteps{4u};
  static constexpr uint8_t kHideSteps{40u};
  static constexpr uint8_t kStretchSteps{8u};
  static constexpr uint8_t kWaitSteps{16u};
  static_assert((kDrawInSteps > 0u) && (kStretchSteps > 0u),
                "a snail that moves its parts one after another");
  // The steps of a round: as many as their counter counts, which begins anew.
  static constexpr uint16_t kStepsPerRound{256u};
};

}  // namespace internal
/*! \endcond */

/*!
 * \brief A snail: it creeps along, feels its way, takes fright and draws itself
 *        into its shell, and after a while comes out again.
 *
 * It stays in the cube, and the ground passes below it: 16 voxels within 7.7 s.
 * It hides within 1.4 s, first its feelers, then its head and its foot, stays
 * in its shell for 2.9 s and comes out within 2.4 s, 15.4 s in all with a rest
 * before it creeps on. An animation for a Player, a step each 60 ms. 3 bytes of
 * RAM and a byte of padding on a processor of 32 bits. In flash DrawBox(),
 * unless the sketch has it.
 */
class Snail {
 public:
  /*!
   * \brief Makes the effect, which steps each `milliseconds_per_step`.
   *
   * \param[in] milliseconds_per_step The time of a step, its own 60 ms where
   *                                  left out; 0 for a step at each
   *                                  Player::Update() but the first.
   */
  explicit Snail(uint16_t milliseconds_per_step =
                     internal::SnailSettings::kMillisecondsPerStep);

  /*! \brief Lets the snail creep on, hide or come out. */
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
  uint8_t step_{0u};
  uint16_t milliseconds_per_step_;
};

}  // namespace ledcube

#endif  // LEDCUBE_SRC_LEDCUBE_EFFECT_SNAIL_H_
