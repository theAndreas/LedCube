// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

/*!
 * \file
 * \brief WaterSurface, waves that drops set off on a surface of water.
 */

#ifndef LEDCUBE_SRC_LEDCUBE_EFFECT_WATERSURFACE_H_
#define LEDCUBE_SRC_LEDCUBE_EFFECT_WATERSURFACE_H_

#include <Utl.h>
#include <stdint.h>
#include <utl/array.h>

#include "ledcube/Frame.h"

namespace ledcube {

/*! \cond */
namespace internal {

/*
 * The configuration of WaterSurface: a value is changed here, and the class's
 * block and docs/effects.md with it. A static_assert checks the bound of each
 * value that has one, beside it, or in the source file where the bound needs
 * the constants of that file.
 */
struct WaterSurfaceSettings {
  static constexpr uint16_t kMillisecondsPerStep{40u};
  // The steps from the splash of a drop to the next drop, at the top.
  static constexpr uint8_t kStepsBetweenDrops{30u};
  static_assert(kStepsBetweenDrops > 0u, "a drop after the first");
  // How far a drop pushes the column it hits down, in 128ths of a voxel, and
  // those at its four sides half as far.
  static constexpr int16_t kPush{416};
  // A wave loses one part in so many of its height each step.
  static constexpr uint8_t kLossOf{32u};
  static_assert(kLossOf > 0u, "a part to lose");
};

// The height of the water in each column above or below its level at rest, in
// 128ths of a voxel, by y and then by x.
using WaterHeights =
    utl::array<utl::array<int16_t, kLedsPerSide>, kLedsPerSide>;

// The water now and a step before, which together say how it moves.
struct Water {
  WaterHeights heights;
  WaterHeights before;
};

// Moves the waves of `water` on by a step: each column is drawn toward the mean
// of the four at its sides; at a wall a wave runs back.
void MoveOn(Water& water);

// Pushes the water down where a drop hits the column at the x and y of
// `column`.
void Splash(Water& water, Voxel column);

}  // namespace internal
/*! \endcond */

/*!
 * \brief A surface of water, on which drops set off waves that run to the
 *        walls, come back and cross one another.
 *
 * One voxel a column shows the surface, at rest in layer 3. A drop falls into a
 * column of chance, a layer a step of 40 ms, and pushes the water down; from
 * there the wave equation moves it, so that rings run out, turn back at the
 * walls and add up where they meet, while they die away. The next drop follows
 * 1.2 s after the splash, before the water is still. Its chance is from the
 * generator that SeedEffects() seeds. An animation for a Player. 262 bytes of
 * RAM, 256 of them the water, and 128 of the stack while it steps.
 */
class WaterSurface {
 public:
  /*!
   * \brief Makes the effect, which steps each `milliseconds_per_step`.
   *
   * \param[in] milliseconds_per_step The time of a step, its own 40 ms where
   *                                  left out; 0 for a step at each
   *                                  Player::Update() but the first.
   */
  explicit WaterSurface(
      uint16_t milliseconds_per_step =
          internal::WaterSurfaceSettings::kMillisecondsPerStep);

  /*!
   * \brief Moves the waves on by a step, and the drop a layer down, or lets the
   *        next one start.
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
  // Lets a drop start at the top, above a column of chance.
  void DropAnew();

  internal::Water water_{};
  // The drop that falls, or the last one, while the next one is waited for.
  Voxel drop_{};
  // The steps until the next drop: none while one falls.
  uint8_t waiting_{1u};
  uint16_t milliseconds_per_step_;
};

}  // namespace ledcube

#endif  // LEDCUBE_SRC_LEDCUBE_EFFECT_WATERSURFACE_H_
