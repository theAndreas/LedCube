// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

/*!
 * \file
 * \brief PressedVoxels, a voxel a column, scattered over the height and pressed
 *        flat against the bottom.
 */

#ifndef LEDCUBE_SRC_LEDCUBE_EFFECT_PRESSEDVOXELS_H_
#define LEDCUBE_SRC_LEDCUBE_EFFECT_PRESSEDVOXELS_H_

#include <stdint.h>

#include "ledcube/Frame.h"
#include "ledcube/effect/BackAndForth.h"

namespace ledcube {

/*! \cond */
namespace internal {

/*
 * The configuration of PressedVoxels: a value is changed here, and the class's
 * block and docs/effects.md with it. A static_assert checks the bound of each
 * value that has one, beside it, or in the source file where the bound needs
 * the constants of that file.
 */
struct PressedVoxelsSettings {
  static constexpr uint16_t kMillisecondsPerStep{100u};
};

}  // namespace internal
/*! \endcond */

/*!
 * \brief A voxel in each column, drawn apart from the bottom to a height of
 *        chance and pressed flat again.
 *
 * It starts as the bottom layer. Each step raises the bound that presses the
 * voxels down by a layer, and each voxel stops at a height of its own, eight of
 * the 64 at each; then the bound comes down again. It is done as the bottom
 * layer after 14 steps, 1.4 s. An animation for a Player. 8 bytes of RAM.
 */
class PressedVoxels {
 public:
  /*!
   * \brief Makes the effect, which steps each `milliseconds_per_step`.
   *
   * \param[in] milliseconds_per_step The time of a step, its own 100 ms where
   *                                  left out; 0 for a step at each
   *                                  Player::Update() but the first.
   */
  explicit PressedVoxels(
      uint16_t milliseconds_per_step =
          internal::PressedVoxelsSettings::kMillisecondsPerStep);

  /*!
   * \brief Raises the bound by a layer, or lowers it.
   */
  void Step();

  /*!
   * \brief Draws the effect on `frame`, whose voxels it darkens first.
   *
   * \param[in,out] frame The frame to draw on.
   */
  void Draw(Frame& frame) const;

  /*! \brief Returns whether the voxels are pressed flat again. */
  bool IsDone() const { return done_; }

  /*! \brief Returns the time of a step, as it was made with. */
  uint16_t GetMillisecondsPerStep() const { return milliseconds_per_step_; }

 private:
  // The highest layer a voxel may lie in.
  internal::BackAndForth bound_{kLastCoordinate};
  bool done_{false};
  // Picks the heights, as the key of a ColumnOrder.
  uint16_t key_{0u};
  uint16_t milliseconds_per_step_;
};

}  // namespace ledcube

#endif  // LEDCUBE_SRC_LEDCUBE_EFFECT_PRESSEDVOXELS_H_
