// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

/*!
 * \file
 * \brief Sparkle, voxels of chance that flash, two at first, then ever more,
 *        and fewer again.
 */

#ifndef LEDCUBE_SRC_LEDCUBE_EFFECT_SPARKLE_H_
#define LEDCUBE_SRC_LEDCUBE_EFFECT_SPARKLE_H_

#include <stdint.h>

#include "ledcube/Frame.h"
#include "ledcube/effect/BackAndForth.h"

namespace ledcube {

/*! \cond */
namespace internal {

/*
 * The configuration of Sparkle: a value is changed here, and the class's block
 * and docs/effects.md with it. A static_assert checks the bound of each value
 * that has one, beside it, or in the source file where the bound needs the
 * constants of that file.
 */
struct SparkleSettings {
  static constexpr uint16_t kMillisecondsPerStep{80u};
  // The voxels that flash at once at the most.
  static constexpr uint8_t kMostAtOnce{20u};
  static_assert(kMostAtOnce >= 2u, "it grows from one voxel to more");
};

}  // namespace internal
/*! \endcond */

/*!
 * \brief Voxels of chance that flash up, two at first, then ever more, up to 20
 *        at once, and fewer again.
 *
 * Each step lights other voxels, one more than the step before until there are
 * 20, then one fewer. It starts dark and is done with a single voxel, after 38
 * steps, 3.04 s. An animation for a Player. 8 bytes of RAM.
 */
class Sparkle {
 public:
  /*!
   * \brief Makes the effect, which steps each `milliseconds_per_step`.
   *
   * \param[in] milliseconds_per_step The time of a step, its own 80 ms where
   *                                  left out; 0 for a step at each
   *                                  Player::Update() but the first.
   */
  explicit Sparkle(uint16_t milliseconds_per_step =
                       internal::SparkleSettings::kMillisecondsPerStep);

  /*!
   * \brief Lights other voxels, one more or one fewer.
   */
  void Step();

  /*!
   * \brief Draws the effect on `frame`, whose voxels it darkens first.
   *
   * \param[in,out] frame The frame to draw on.
   */
  void Draw(Frame& frame) const;

  /*! \brief Returns whether it is down to a single voxel again. */
  bool IsDone() const { return done_; }

  /*! \brief Returns the time of a step, as it was made with. */
  uint16_t GetMillisecondsPerStep() const { return milliseconds_per_step_; }

 private:
  // The voxels lit beyond the first.
  internal::BackAndForth more_{internal::SparkleSettings::kMostAtOnce - 1u};
  bool done_{false};
  // Where the order of the voxels starts that it lights the first of, 0 before
  // the first step.
  uint16_t start_{0u};
  uint16_t milliseconds_per_step_;
};

}  // namespace ledcube

#endif  // LEDCUBE_SRC_LEDCUBE_EFFECT_SPARKLE_H_
