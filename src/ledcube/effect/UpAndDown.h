// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

/*!
 * \file
 * \brief UpAndDown, the voxels of the top layer dropping one by one to the
 *        bottom and rising again.
 */

#ifndef LEDCUBE_SRC_LEDCUBE_EFFECT_UPANDDOWN_H_
#define LEDCUBE_SRC_LEDCUBE_EFFECT_UPANDDOWN_H_

#include <stdint.h>

#include "ledcube/Frame.h"

namespace ledcube {

/*! \cond */
namespace internal {

/*
 * The configuration of UpAndDown: a value is changed here, and the class's
 * block and docs/effects.md with it. A static_assert checks the bound of each
 * value that has one, beside it, or in the source file where the bound needs
 * the constants of that file.
 */
struct UpAndDownSettings {
  static constexpr uint16_t kMillisecondsPerStep{50u};
  // The steps all wait at either end.
  static constexpr uint8_t kHold{11u};
};

}  // namespace internal
/*! \endcond */

/*!
 * \brief A voxel in each of the 64 columns, all in the top layer at first,
 *        which drop one by one to the bottom, a layer a step, and once all have
 *        landed, rise one by one again.
 *
 * A column starts each step, in an order of chance from the generator that
 * SeedEffects() seeds; they rise in an order of their own, as a rule another.
 * All wait 11 steps at the top first: the first drops at step 12, the last
 * lands at step 81; all wait 11 steps at the bottom, the first rises at step
 * 93 and the last is up at step 162; after 11 steps more at the top it is
 * done, after 173 steps, 8.65 s, with the top layer lit, where the next run
 * starts. An animation for a Player. 7 bytes of RAM; in flash ColumnOrder.
 */
class UpAndDown {
 public:
  /*!
   * \brief Makes the effect, which steps each `milliseconds_per_step`.
   *
   * \param[in] milliseconds_per_step The time of a step, its own 50 ms where
   *                                  left out; 0 for a step at each
   *                                  Player::Update() but the first.
   */
  explicit UpAndDown(uint16_t milliseconds_per_step =
                         internal::UpAndDownSettings::kMillisecondsPerStep);

  /*!
   * \brief Lets the voxels drop, or rise, a step; at the first step, draws
   *        their orders first; once done, stays at the top.
   */
  void Step();

  /*!
   * \brief Draws the voxels on `frame`, which it darkens first.
   *
   * \param[in,out] frame The frame to draw on.
   */
  void Draw(Frame& frame) const;

  /*!
   * \brief Returns whether the voxels have dropped, risen and been held at the
   *        top.
   */
  bool IsDone() const;

  /*! \brief Returns the time of a step, as it was made with. */
  uint16_t GetMillisecondsPerStep() const { return milliseconds_per_step_; }

 private:
  // The layer of the voxel in the column at the x and y of `column`.
  uint8_t LayerOf(Voxel column) const;

  // The orders of chance, the low half for dropping, the high for rising.
  uint32_t orders_{0u};
  // The steps made, 0 before the first.
  uint8_t steps_{0u};
  uint16_t milliseconds_per_step_;
};

}  // namespace ledcube

#endif  // LEDCUBE_SRC_LEDCUBE_EFFECT_UPANDDOWN_H_
