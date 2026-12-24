// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

/*!
 * \file
 * \brief FillingPlanes, the cube filled plane by plane and emptied again, along
 *        each axis.
 */

#ifndef LEDCUBE_SRC_LEDCUBE_EFFECT_FILLINGPLANES_H_
#define LEDCUBE_SRC_LEDCUBE_EFFECT_FILLINGPLANES_H_

#include <stdint.h>

#include "ledcube/Frame.h"

namespace ledcube {

/*! \cond */
namespace internal {

/*
 * The configuration of FillingPlanes: a value is changed here, and the class's
 * block and docs/effects.md with it. A static_assert checks the bound of each
 * value that has one, beside it, or in the source file where the bound needs
 * the constants of that file.
 */
struct FillingPlanesSettings {
  static constexpr uint16_t kMillisecondsPerStep{80u};
};

}  // namespace internal
/*! \endcond */

/*!
 * \brief The cube filled plane by plane and emptied again, along z, then x,
 *        then y.
 *
 * It starts dark. Along an axis a plane more is lit each step from 0 to 7, and
 * then a plane more is dark from 0 on. It is done dark after 48 steps, 3.84 s.
 * An animation for a Player. 3 bytes of RAM.
 */
class FillingPlanes {
 public:
  /*!
   * \brief Makes the effect, which steps each `milliseconds_per_step`.
   *
   * \param[in] milliseconds_per_step The time of a step, its own 80 ms where
   *                                  left out; 0 for a step at each
   *                                  Player::Update() but the first.
   */
  explicit FillingPlanes(
      uint16_t milliseconds_per_step =
          internal::FillingPlanesSettings::kMillisecondsPerStep);

  /*!
   * \brief Fills or empties a plane more.
   */
  void Step();

  /*!
   * \brief Draws the effect on `frame`, whose voxels it darkens first.
   *
   * \param[in,out] frame The frame to draw on.
   */
  void Draw(Frame& frame) const;

  /*!
   * \brief Returns whether the cube has been filled and emptied along each
   *        axis.
   */
  bool IsDone() const { return step_ == kSteps; }

  /*! \brief Returns the time of a step, as it was made with. */
  uint16_t GetMillisecondsPerStep() const { return milliseconds_per_step_; }

 private:
  // Along an axis the cube is filled and emptied, a plane a step.
  static constexpr uint8_t kStepsPerAxis{2u * kLedsPerSide};
  static constexpr uint8_t kSteps{3u * kStepsPerAxis};

  uint8_t step_{0u};
  uint16_t milliseconds_per_step_;
};

}  // namespace ledcube

#endif  // LEDCUBE_SRC_LEDCUBE_EFFECT_FILLINGPLANES_H_
