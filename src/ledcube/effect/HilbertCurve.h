// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

/*!
 * \file
 * \brief HilbertCurve, a Hilbert curve that fills the cube and draws back.
 */

#ifndef LEDCUBE_SRC_LEDCUBE_EFFECT_HILBERTCURVE_H_
#define LEDCUBE_SRC_LEDCUBE_EFFECT_HILBERTCURVE_H_

#include <stdint.h>

#include "ledcube/Frame.h"
#include "ledcube/graphics/hilbert.h"

namespace ledcube {

/*! \cond */
namespace internal {

/*
 * The configuration of HilbertCurve: a value is changed here, and the class's
 * block and docs/effects.md with it. A static_assert checks the bound of each
 * value that has one, beside it, or in the source file where the bound needs
 * the constants of that file.
 */
struct HilbertCurveSettings {
  static constexpr uint16_t kMillisecondsPerStep{40u};
  static constexpr uint16_t kVoxelsPerStep{4u};
};

}  // namespace internal
/*! \endcond */

/*!
 * \brief A Hilbert curve, one path through all 512 voxels, that fills the cube
 *        and then draws its start in after it.
 *
 * It starts dark. Its head moves 4 voxels a step from 0, 0, 0 to the corner at
 * the other end, 128 steps, and then its tail follows as fast. It is done dark
 * after 256 steps, 10.24 s. It draws up to 512 voxels each by itself, so Draw()
 * takes up to 25 ms on an Uno. An animation for a Player. 4 bytes of
 * RAM.
 */
class HilbertCurve {
 public:
  /*!
   * \brief Makes the effect, which steps each `milliseconds_per_step`.
   *
   * \param[in] milliseconds_per_step The time of a step, its own 40 ms where
   *                                  left out; 0 for a step at each
   *                                  Player::Update() but the first.
   */
  explicit HilbertCurve(
      uint16_t milliseconds_per_step =
          internal::HilbertCurveSettings::kMillisecondsPerStep);

  /*!
   * \brief Moves the head on by 4 voxels, or the tail once the cube is full.
   */
  void Step();

  /*!
   * \brief Draws the effect on `frame`, whose voxels it darkens first.
   *
   * \param[in,out] frame The frame to draw on.
   */
  void Draw(Frame& frame) const;

  /*! \brief Returns whether the curve has drawn itself in. */
  bool IsDone() const { return step_ == kSteps; }

  /*! \brief Returns the time of a step, as it was made with. */
  uint16_t GetMillisecondsPerStep() const { return milliseconds_per_step_; }

 private:
  using Settings = internal::HilbertCurveSettings;

  static constexpr uint16_t kVoxels{internal::kVoxelsOnHilbertCurve};
  static constexpr uint16_t kStepsToFill{kVoxels / Settings::kVoxelsPerStep};
  static constexpr uint16_t kSteps{2u * kStepsToFill};
  static_assert((kVoxels % Settings::kVoxelsPerStep) == 0u,
                "the last step fills the cube");

  uint16_t step_{0u};
  uint16_t milliseconds_per_step_;
};

}  // namespace ledcube

#endif  // LEDCUBE_SRC_LEDCUBE_EFFECT_HILBERTCURVE_H_
