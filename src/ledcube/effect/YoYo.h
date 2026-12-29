// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

/*!
 * \file
 * \brief YoYo, a yo-yo that runs down its string and climbs it.
 */

#ifndef LEDCUBE_SRC_LEDCUBE_EFFECT_YOYO_H_
#define LEDCUBE_SRC_LEDCUBE_EFFECT_YOYO_H_

#include <stdint.h>

#include "ledcube/Frame.h"

namespace ledcube {

/*! \cond */
namespace internal {

/*
 * The configuration of YoYo: a value is changed here, and the class's
 * block and docs/effects.md with it. A static_assert checks the bound of each
 * value that has one, beside it, or in the source file where the bound needs
 * the constants of that file.
 */
struct YoYoSettings {
  static constexpr uint16_t kMillisecondsPerStep{40u};
  // The steps in which it runs down, and climbs; in which it sleeps at the end
  // of its string; and in which it rests in the hand.
  static constexpr uint8_t kRunSteps{16u};
  static constexpr uint8_t kSleepSteps{32u};
  static constexpr uint8_t kRestSteps{8u};
  static_assert(kRunSteps > 0u, "a yo-yo that runs");
  // The steps until its discs have turned by another eighth.
  static constexpr uint8_t kStepsPerEighth{2u};
  static_assert(kStepsPerEighth > 0u, "discs that turn");
};

}  // namespace internal
/*! \endcond */

/*!
 * \brief A yo-yo that runs down its string, sleeps at its end while it spins
 *        on, and climbs back into the hand.
 *
 * It gathers speed on its way down and loses it on its way up, 0.64 s each,
 * sleeps for 1.28 s and rests in the hand for 0.32 s: 2.88 s in all, a step
 * each 40 ms. An animation for a Player. 3 bytes of RAM and a byte of padding
 * on a processor of 32 bits.
 */
class YoYo {
 public:
  /*!
   * \brief Makes the effect, which steps each `milliseconds_per_step`.
   *
   * \param[in] milliseconds_per_step The time of a step, its own 40 ms where
   *                                  left out; 0 for a step at each
   *                                  Player::Update() but the first.
   */
  explicit YoYo(uint16_t milliseconds_per_step =
                    internal::YoYoSettings::kMillisecondsPerStep);

  /*! \brief Lets the yo-yo run on. */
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

#endif  // LEDCUBE_SRC_LEDCUBE_EFFECT_YOYO_H_
