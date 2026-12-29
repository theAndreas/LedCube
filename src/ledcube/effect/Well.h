// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

/*!
 * \file
 * \brief Well, a bucket that is wound down a well and comes up full.
 */

#ifndef LEDCUBE_SRC_LEDCUBE_EFFECT_WELL_H_
#define LEDCUBE_SRC_LEDCUBE_EFFECT_WELL_H_

#include <stdint.h>

#include "ledcube/Frame.h"

namespace ledcube {

/*! \cond */
namespace internal {

/*
 * The configuration of Well: a value is changed here, and the class's
 * block and docs/effects.md with it. A static_assert checks the bound of each
 * value that has one, beside it, or in the source file where the bound needs
 * the constants of that file.
 */
struct WellSettings {
  static constexpr uint16_t kMillisecondsPerStep{40u};
  // The steps in which the bucket is wound down, fills, is wound up, pours out
  // its water, and hangs until it is let down again.
  static constexpr uint8_t kLowerSteps{64u};
  static constexpr uint8_t kFillSteps{24u};
  static constexpr uint8_t kRaiseSteps{96u};
  static constexpr uint8_t kPourSteps{40u};
  static constexpr uint8_t kRestSteps{32u};
  static_assert((kLowerSteps > 0u) && (kRaiseSteps > 0u) && (kPourSteps > 0u),
                "a bucket that moves, and water that flows");
  // The steps of a round: as many as their counter counts, which begins anew.
  static constexpr uint16_t kStepsPerRound{256u};
  static_assert((kLowerSteps + kFillSteps + kRaiseSteps + kPourSteps +
                 kRestSteps) == kStepsPerRound,
                "a round as long as the counter of its steps");
};

}  // namespace internal
/*! \endcond */

/*!
 * \brief A draw well: a bucket is wound down its shaft on a rope, comes up full
 *        and pours its water out over the edge.
 *
 * The crank at the side of the winch turns once for each voxel of the rope. The
 * bucket is 4 voxels down within 2.56 s, fills within 0.96 s, is up again
 * within 3.84 s, heavier as it is, and pours for 1.6 s; after 1.28 s more it
 * goes down again: 10.24 s in all, a step each 40 ms. An animation for a
 * Player. 3 bytes of RAM and a byte of padding on a processor of 32 bits. In
 * flash DrawBox(), DrawLine() and Sine() with its table of 65 bytes, unless the
 * sketch has them.
 */
class Well {
 public:
  /*!
   * \brief Makes the effect, which steps each `milliseconds_per_step`.
   *
   * \param[in] milliseconds_per_step The time of a step, its own 40 ms where
   *                                  left out; 0 for a step at each
   *                                  Player::Update() but the first.
   */
  explicit Well(uint16_t milliseconds_per_step =
                    internal::WellSettings::kMillisecondsPerStep);

  /*! \brief Winds on, fills the bucket or pours it out. */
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

#endif  // LEDCUBE_SRC_LEDCUBE_EFFECT_WELL_H_
