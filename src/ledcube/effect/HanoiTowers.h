// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

/*!
 * \file
 * \brief HanoiTowers, the puzzle of three discs that solves itself.
 */

#ifndef LEDCUBE_SRC_LEDCUBE_EFFECT_HANOITOWERS_H_
#define LEDCUBE_SRC_LEDCUBE_EFFECT_HANOITOWERS_H_

#include <Utl.h>
#include <stdint.h>
#include <utl/array.h>

#include "ledcube/Frame.h"

namespace ledcube {

/*! \cond */
namespace internal {

/*
 * The configuration of HanoiTowers: a value is changed here, and the class's
 * block and docs/effects.md with it. A static_assert checks the bound of each
 * value that has one, beside it, or in the source file where the bound needs
 * the constants of that file.
 */
struct HanoiTowersSettings {
  static constexpr uint16_t kMillisecondsPerStep{60u};
  // The steps a disc rests on its place before the next is lifted.
  static constexpr uint8_t kRestSteps{3u};
};

}  // namespace internal
/*! \endcond */

/*!
 * \brief The towers of Hanoi: three discs that move from one place to another,
 *        one at a time and never a larger one onto a smaller.
 *
 * The tower stands on another of the three places after seven moves, and goes
 * on to the next. A move takes 1.14 s and a tower 7.98 s, a step each 60 ms. An
 * animation for a Player. 7 bytes of RAM and a byte of padding on a processor
 * of 32 bits. In flash DrawBox(), unless the sketch has it.
 */
class HanoiTowers {
 public:
  /*!
   * \brief Makes the effect, which steps each `milliseconds_per_step`.
   *
   * \param[in] milliseconds_per_step The time of a step, its own 60 ms where
   *                                  left out; 0 for a step at each
   *                                  Player::Update() but the first.
   */
  explicit HanoiTowers(uint16_t milliseconds_per_step =
                           internal::HanoiTowersSettings::kMillisecondsPerStep);

  /*! \brief Moves a disc on. */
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
  // The place of each disc, the smallest first.
  utl::array<uint8_t, 3> places_{};
  // The move of the tower, from 1 on, and the step of the move.
  uint8_t move_{1u};
  uint8_t step_{0u};
  uint16_t milliseconds_per_step_;
};

}  // namespace ledcube

#endif  // LEDCUBE_SRC_LEDCUBE_EFFECT_HANOITOWERS_H_
