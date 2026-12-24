// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

/*!
 * \file
 * \brief FoldingPlane, an upright plane that folds from wall to wall as a door
 *        does.
 */

#ifndef LEDCUBE_SRC_LEDCUBE_EFFECT_FOLDINGPLANE_H_
#define LEDCUBE_SRC_LEDCUBE_EFFECT_FOLDINGPLANE_H_

#include <stdint.h>

#include "ledcube/Frame.h"
#include "ledcube/math/sine.h"

namespace ledcube {

/*! \cond */
namespace internal {

/*
 * The configuration of FoldingPlane: a value is changed here, and the class's
 * block and docs/effects.md with it. A static_assert checks the bound of each
 * value that has one, beside it, or in the source file where the bound needs
 * the constants of that file.
 */
struct FoldingPlaneSettings {
  static constexpr uint16_t kMillisecondsPerStep{60u};
  // The steps of a quarter turn from a face to the next.
  static constexpr uint8_t kStepsPerFold{8u};
};

}  // namespace internal
/*! \endcond */

/*!
 * \brief An upright plane that folds as a door from one side face of the cube
 *        to the next, hinged at the edge between them.
 *
 * It starts on the face at y 0 and swings a quarter turn about the upright edge
 * at x 0 onto the face at x 0, then about the next edge, and so round the cube.
 * It is done back on the face at y 0, after 32 steps, 1.92 s. An animation for
 * a Player. 3 bytes of RAM. In flash Sine() with its table of 65 bytes, unless
 * the sketch has it.
 */
class FoldingPlane {
 public:
  /*!
   * \brief Makes the effect, which steps each `milliseconds_per_step`.
   *
   * \param[in] milliseconds_per_step The time of a step, its own 60 ms where
   *                                  left out; 0 for a step at each
   *                                  Player::Update() but the first.
   */
  explicit FoldingPlane(
      uint16_t milliseconds_per_step =
          internal::FoldingPlaneSettings::kMillisecondsPerStep);

  /*!
   * \brief Swings the plane on by a step.
   */
  void Step();

  /*!
   * \brief Draws the effect on `frame`, whose voxels it darkens first.
   *
   * \param[in,out] frame The frame to draw on.
   */
  void Draw(Frame& frame) const;

  /*! \brief Returns whether the plane has gone round the four faces. */
  bool IsDone() const { return step_ == kSteps; }

  /*! \brief Returns the time of a step, as it was made with. */
  uint16_t GetMillisecondsPerStep() const { return milliseconds_per_step_; }

 private:
  using Settings = internal::FoldingPlaneSettings;

  // The four faces, a fold each.
  static constexpr uint8_t kSteps{4u * Settings::kStepsPerFold};
  static_assert((kQuarterTurn % Settings::kStepsPerFold) == 0u,
                "a fold ends on the face");

  uint8_t step_{0u};
  uint16_t milliseconds_per_step_;
};

}  // namespace ledcube

#endif  // LEDCUBE_SRC_LEDCUBE_EFFECT_FOLDINGPLANE_H_
