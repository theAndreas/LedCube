// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

/*!
 * \file
 * \brief ConveyorBelt, boxes that ride along a belt and drop off its end.
 */

#ifndef LEDCUBE_SRC_LEDCUBE_EFFECT_CONVEYORBELT_H_
#define LEDCUBE_SRC_LEDCUBE_EFFECT_CONVEYORBELT_H_

#include <stdint.h>

#include "ledcube/Frame.h"

namespace ledcube {

/*! \cond */
namespace internal {

/*
 * The configuration of ConveyorBelt: a value is changed here, and the class's
 * block and docs/effects.md with it. A static_assert checks the bound of each
 * value that has one, beside it, or in the source file where the bound needs
 * the constants of that file.
 */
struct ConveyorBeltSettings {
  static constexpr uint16_t kMillisecondsPerStep{50u};
  // The steps in which the belt runs on by a voxel, and those in which a box
  // falls onto it.
  static constexpr uint8_t kStepsPerVoxel{5u};
  static constexpr uint8_t kFallSteps{6u};
  static_assert((kStepsPerVoxel > 0u) && (kFallSteps > 0u),
                "a belt and a box that take time");
  static_assert(kFallSteps <= (2u * kStepsPerVoxel),
                "a box that has landed when it rides on");
};

}  // namespace internal
/*! \endcond */

/*!
 * \brief A conveyor belt: a box falls onto its one end, rides along and drops
 *        off the other, as the next one comes.
 *
 * The belt runs round by a voxel each 0.25 s, and two dark seams on it show how
 * fast. A box is 2 x 2 x 2 voxels, falls onto it within 0.3 s, and the next one
 * comes after 1.75 s. An animation for a Player, a step each 50 ms. 3 bytes of
 * RAM and a byte of padding on a processor of 32 bits.
 */
class ConveyorBelt {
 public:
  /*!
   * \brief Makes the effect, which steps each `milliseconds_per_step`.
   *
   * \param[in] milliseconds_per_step The time of a step, its own 50 ms where
   *                                  left out; 0 for a step at each
   *                                  Player::Update() but the first.
   */
  explicit ConveyorBelt(
      uint16_t milliseconds_per_step =
          internal::ConveyorBeltSettings::kMillisecondsPerStep);

  /*! \brief Runs the belt on. */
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

#endif  // LEDCUBE_SRC_LEDCUBE_EFFECT_CONVEYORBELT_H_
