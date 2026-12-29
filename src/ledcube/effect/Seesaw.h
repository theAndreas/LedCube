// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

/*!
 * \file
 * \brief Seesaw, two weights that throw each other up by turns.
 */

#ifndef LEDCUBE_SRC_LEDCUBE_EFFECT_SEESAW_H_
#define LEDCUBE_SRC_LEDCUBE_EFFECT_SEESAW_H_

#include <stdint.h>

#include "ledcube/Frame.h"

namespace ledcube {

/*! \cond */
namespace internal {

/*
 * The configuration of Seesaw: a value is changed here, and the class's
 * block and docs/effects.md with it. A static_assert checks the bound of each
 * value that has one, beside it, or in the source file where the bound needs
 * the constants of that file.
 */
struct SeesawSettings {
  static constexpr uint16_t kMillisecondsPerStep{40u};
  // The steps in which the plank tips over, and those in which the weight it
  // has thrown flies.
  static constexpr uint8_t kTipSteps{4u};
  static constexpr uint8_t kFlightSteps{28u};
  static_assert((kTipSteps > 0u) && (kFlightSteps > 0u),
                "a plank and a weight that take time");
  static constexpr uint8_t kLongestFlight{64u};
  static_assert(kFlightSteps <= kLongestFlight,
                "an arc whose heights fit into an int of 16 bits");
};

}  // namespace internal
/*! \endcond */

/*!
 * \brief A seesaw: a weight falls on the raised end of the plank and throws up
 *        the one on the other end, which falls back and throws up the first.
 *
 * A weight is 2 x 2 x 2 voxels and flies up to the top of the cube; the plank
 * is 8 voxels long and 4 wide. It tips over within 0.16 s, and the weight flies
 * for 1.12 s: both have had their turn after 2.56 s. An animation for a Player,
 * a step each 40 ms. 3 bytes of RAM and a byte of padding on a processor of 32
 * bits. In flash DrawBox(), unless the sketch has it.
 */
class Seesaw {
 public:
  /*!
   * \brief Makes the effect, which steps each `milliseconds_per_step`.
   *
   * \param[in] milliseconds_per_step The time of a step, its own 40 ms where
   *                                  left out; 0 for a step at each
   *                                  Player::Update() but the first.
   */
  explicit Seesaw(uint16_t milliseconds_per_step =
                      internal::SeesawSettings::kMillisecondsPerStep);

  /*! \brief Tips the plank on, or lets the weight fly on. */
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

#endif  // LEDCUBE_SRC_LEDCUBE_EFFECT_SEESAW_H_
