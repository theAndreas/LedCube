// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

/*!
 * \file
 * \brief Staircase, balls that hop down a flight of stairs.
 */

#ifndef LEDCUBE_SRC_LEDCUBE_EFFECT_STAIRCASE_H_
#define LEDCUBE_SRC_LEDCUBE_EFFECT_STAIRCASE_H_

#include <stdint.h>

#include "ledcube/Frame.h"

namespace ledcube {

/*! \cond */
namespace internal {

/*
 * The configuration of Staircase: a value is changed here, and the class's
 * block and docs/effects.md with it. A static_assert checks the bound of each
 * value that has one, beside it, or in the source file where the bound needs
 * the constants of that file.
 */
struct StaircaseSettings {
  static constexpr uint16_t kMillisecondsPerStep{50u};
  // The steps of a hop from one stair to the next.
  static constexpr uint8_t kHopSteps{8u};
  static_assert(kHopSteps >= 3u, "a hop that rises and falls");
};

}  // namespace internal
/*! \endcond */

/*!
 * \brief A flight of four stairs, and two balls that hop down it by turns,
 *        stair by stair, and out of the cube.
 *
 * A hop takes 0.4 s, and each ball comes anew every 2 s, a step each 50 ms. An
 * animation for a Player. 3 bytes of RAM and a byte of padding on a processor
 * of 32 bits. In flash DrawBox(), unless the sketch has it.
 */
class Staircase {
 public:
  /*!
   * \brief Makes the effect, which steps each `milliseconds_per_step`.
   *
   * \param[in] milliseconds_per_step The time of a step, its own 50 ms where
   *                                  left out; 0 for a step at each
   *                                  Player::Update() but the first.
   */
  explicit Staircase(uint16_t milliseconds_per_step =
                         internal::StaircaseSettings::kMillisecondsPerStep);

  /*! \brief Lets the balls hop on. */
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

#endif  // LEDCUBE_SRC_LEDCUBE_EFFECT_STAIRCASE_H_
