// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

/*!
 * \file
 * \brief TurningSlices, voxels of chance whose slices turn a quarter one after
 *        another, as the layers of a puzzle cube turn.
 */

#ifndef LEDCUBE_SRC_LEDCUBE_EFFECT_TURNINGSLICES_H_
#define LEDCUBE_SRC_LEDCUBE_EFFECT_TURNINGSLICES_H_

#include <stdint.h>

#include "ledcube/Frame.h"
#include "ledcube/graphics/transform.h"

namespace ledcube {

/*! \cond */
namespace internal {

/*
 * The configuration of TurningSlices: a value is changed here, and the class's
 * block and the README with it. A static_assert checks the bound of each value
 * that has one, beside it, or in the source file where the bound needs the
 * constants of that file.
 */
struct TurningSlicesSettings {
  static constexpr uint16_t kMillisecondsPerStep{40u};
  // The planes of a slice, side by side, that turn together.
  static constexpr uint8_t kPlanesPerSlice{2u};
  static_assert((kPlanesPerSlice > 0u) &&
                    ((kLedsPerSide % kPlanesPerSlice) == 0u),
                "slices that each hold a plane and fill the cube");
  // The steps the cube rests after a quarter turn, before the next.
  static constexpr uint8_t kRestSteps{5u};
  // A voxel is lit with a chance of 1 in 4.
  static constexpr uint32_t kLitOneIn{4u};
  static_assert(kLitOneIn > 1u, "voxels of chance of which not every one lit");
};

// A slice that turns: its first plane, the others after it along its axis,
// and the direction.
struct Slice {
  Plane first;
  RotationDirection direction;
};

/*
 * A slice of chance: an axis, one of the slices along it and a direction, each
 * as likely; its chance from the generator SeedEffects() seeds.
 */
Slice SliceOfChance();

/*
 * A frame of voxels of chance, each lit with a chance of 1 in
 * TurningSlicesSettings::kLitOneIn; its chance from the generator
 * SeedEffects() seeds.
 */
Frame FrameOfChance();

/*
 * The steps of a quarter turn, 0 to 6, at which `circle`, 1 to 4, moves on by a
 * voxel, step s as bit s: the outer circle at each, the inner ones as seldom as
 * they are shorter, so that all reach the quarter at the last step together.
 */
uint8_t StepsMovingOf(uint8_t circle);

// Turns `slice` of `frame` by `step` of a quarter turn: each circle of its
// planes a voxel on where StepsMovingOf() says so.
void TurnSliceAt(Frame& frame, Slice slice, uint8_t step);

}  // namespace internal
/*! \endcond */

/*!
 * \brief Turning slices: voxels of chance, of which a slice of 2 planes turns a
 *        quarter, then the next, as the layers of a puzzle cube turn, on and
 *        on.
 *
 * About a voxel in 4 is lit, by chance. Each turn takes a slice of chance, 2
 * planes side by side across an axis of chance, and turns it a quarter in a
 * direction of chance, a step each 40 ms: in 7 steps its outer circle moves 7
 * voxels on, the inner ones fewer, so that all reach the quarter together.
 * Then the cube rests 200 ms before the next turn. It draws its chance from
 * the generator that SeedEffects() seeds. An animation for a Player. 71 bytes
 * of RAM.
 */
class TurningSlices {
 public:
  /*! \brief Makes the effect, which steps each 40 ms. */
  TurningSlices() = default;

  /*!
   * \brief Makes the effect, which steps each `milliseconds_per_step`.
   *
   * \param[in] milliseconds_per_step The time of a step; 0 for a step at each
   *                                  Player::Update() but the first.
   */
  explicit TurningSlices(uint16_t milliseconds_per_step);

  /*!
   * \brief Turns the slice a step on, or rests, and takes the next slice once
   *        the rest is over; at the first step, lights the voxels of chance
   *        first, so that an effect that holds them is made when compiling
   *        (M-5).
   */
  void Step();

  /*!
   * \brief Draws the voxels on `frame`, in place of what it showed.
   *
   * \param[in,out] frame The frame to draw on.
   */
  void Draw(Frame& frame) const;

  /*! \brief Returns false: the slices turn on and on. */
  static constexpr bool IsDone() { return false; }

  /*! \brief Returns the time of a step, as it was made with. */
  uint16_t GetMillisecondsPerStep() const { return milliseconds_per_step_; }

 private:
  Frame voxels_{};
  internal::Slice slice_{Plane{Axis::kX, 0u}, RotationDirection::kClockwise};
  // The step of the turn and of the rest after it.
  uint8_t step_{0u};
  // Whether the first step has lit the voxels.
  bool started_{false};
  uint16_t milliseconds_per_step_{
      internal::TurningSlicesSettings::kMillisecondsPerStep};
};

}  // namespace ledcube

#endif  // LEDCUBE_SRC_LEDCUBE_EFFECT_TURNINGSLICES_H_
