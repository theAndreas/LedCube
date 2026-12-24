// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

/*!
 * \file
 * \brief DroppingLayer, a layer that drops row by row and rises again from its
 *        middle.
 */

#ifndef LEDCUBE_SRC_LEDCUBE_EFFECT_DROPPINGLAYER_H_
#define LEDCUBE_SRC_LEDCUBE_EFFECT_DROPPINGLAYER_H_

#include <stdint.h>

#include "ledcube/Frame.h"

namespace ledcube {

/*! \cond */
namespace internal {

/*
 * The configuration of DroppingLayer: a value is changed here, and the class's
 * block and docs/effects.md with it. A static_assert checks the bound of each
 * value that has one, beside it, or in the source file where the bound needs
 * the constants of that file.
 */
struct DroppingLayerSettings {
  static constexpr uint16_t kMillisecondsPerStep{50u};
  // The steps between the start of a row or a ring and that of the next.
  static constexpr uint8_t kStepsBetween{2u};
  static constexpr uint8_t kRestSteps{4u};
};

}  // namespace internal
/*! \endcond */

/*!
 * \brief The top layer drops to the bottom row by row, and rises again from its
 *        middle outward.
 *
 * The row at y 0 falls first, a layer a step, and each next 2 steps after it;
 * on the way up the four columns about the axis start, and each square ring 2
 * steps after the one inside it. It rests 4 steps at either end and is done
 * after 42 steps, 2.1 s. An animation for a Player. 3 bytes of RAM.
 */
class DroppingLayer {
 public:
  /*!
   * \brief Makes the effect, which steps each `milliseconds_per_step`.
   *
   * \param[in] milliseconds_per_step The time of a step, its own 50 ms where
   *                                  left out; 0 for a step at each
   *                                  Player::Update() but the first.
   */
  explicit DroppingLayer(
      uint16_t milliseconds_per_step =
          internal::DroppingLayerSettings::kMillisecondsPerStep);

  /*!
   * \brief Moves the voxels that are on their way by a layer.
   */
  void Step();

  /*!
   * \brief Draws the effect on `frame`, whose voxels it darkens first.
   *
   * \param[in,out] frame The frame to draw on.
   */
  void Draw(Frame& frame) const;

  /*! \brief Returns whether the layer is back at the top. */
  bool IsDone() const { return step_ == kSteps; }

  /*! \brief Returns the time of a step, as it was made with. */
  uint16_t GetMillisecondsPerStep() const { return milliseconds_per_step_; }

 private:
  using Settings = internal::DroppingLayerSettings;

  // The way of a voxel, and the wait of the last row and of the outer ring.
  static constexpr uint8_t kDropSteps{
      kLastCoordinate + (kLastCoordinate * Settings::kStepsBetween) +
      Settings::kRestSteps};
  static constexpr uint8_t kRiseSteps{
      kLastCoordinate + (3u * Settings::kStepsBetween) + Settings::kRestSteps};
  static constexpr uint8_t kSteps{kDropSteps + kRiseSteps};

  // The layer of the voxel at the x and y of `column` at this step.
  uint8_t LayerOf(Voxel column) const;

  uint8_t step_{0u};
  uint16_t milliseconds_per_step_;
};

}  // namespace ledcube

#endif  // LEDCUBE_SRC_LEDCUBE_EFFECT_DROPPINGLAYER_H_
