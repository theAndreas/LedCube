// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

/*!
 * \file
 * \brief Slinky, a spring that walks down a winding stair.
 */

#ifndef LEDCUBE_SRC_LEDCUBE_EFFECT_SLINKY_H_
#define LEDCUBE_SRC_LEDCUBE_EFFECT_SLINKY_H_

#include <stdint.h>

#include "ledcube/Frame.h"

namespace ledcube {

/*! \cond */
namespace internal {

/*
 * The configuration of Slinky: a value is changed here, and the class's
 * block and docs/effects.md with it. A static_assert checks the bound of each
 * value that has one, beside it, or in the source file where the bound needs
 * the constants of that file.
 */
struct SlinkySettings {
  static constexpr uint16_t kMillisecondsPerStep{40u};
  // A hop from a stair to the next: how many steps later each ring follows the
  // one before, how long one flies, and how long the spring rests.
  static constexpr uint8_t kStepsBetweenRings{4u};
  static constexpr uint8_t kFlightSteps{16u};
  static constexpr uint8_t kRestSteps{4u};
  static_assert(kFlightSteps > 0u, "a ring that flies");
};

}  // namespace internal
/*! \endcond */

/*!
 * \brief A slinky: a spring that walks down a winding stair, end over end.
 *
 * Its rings leave the stair one after the other, the highest first, fly in an
 * arch and pile up on the next stair the other way round. The stair rises as
 * the spring goes down, so that it stays in sight and never ends. A stair
 * takes 1.6 s, and a round of four 6.4 s, a step each 40 ms. An animation for
 * a Player. 4 bytes of RAM. In flash DrawBox() and Sine() with its table of 65
 * bytes, unless the sketch has them.
 */
class Slinky {
 public:
  /*!
   * \brief Makes the effect, which steps each `milliseconds_per_step`.
   *
   * \param[in] milliseconds_per_step The time of a step, its own 40 ms where
   *                                  left out; 0 for a step at each
   *                                  Player::Update() but the first.
   */
  explicit Slinky(uint16_t milliseconds_per_step =
                      internal::SlinkySettings::kMillisecondsPerStep);

  /*! \brief Lets the rings fly on. */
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
  // The quarter of the cube whose stair the spring leaves.
  uint8_t quarter_{0u};
  uint16_t milliseconds_per_step_;
};

}  // namespace ledcube

#endif  // LEDCUBE_SRC_LEDCUBE_EFFECT_SLINKY_H_
