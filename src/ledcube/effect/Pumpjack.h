// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

/*!
 * \file
 * \brief Pumpjack, a pump that nods over its oil well.
 */

#ifndef LEDCUBE_SRC_LEDCUBE_EFFECT_PUMPJACK_H_
#define LEDCUBE_SRC_LEDCUBE_EFFECT_PUMPJACK_H_

#include <stdint.h>

#include "ledcube/Frame.h"

namespace ledcube {

/*! \cond */
namespace internal {

/*
 * The configuration of Pumpjack: a value is changed here, and the class's
 * block and docs/effects.md with it. A static_assert checks the bound of each
 * value that has one, beside it, or in the source file where the bound needs
 * the constants of that file.
 */
struct PumpjackSettings {
  static constexpr uint16_t kMillisecondsPerStep{40u};
  // In 256ths of a turn: how far it goes on in its nod on a step.
  static constexpr uint8_t kAnglePerStep{4u};
};

}  // namespace internal
/*! \endcond */

/*!
 * \brief A pump over an oil well: a beam that nods on its stand, a rod from its
 *        head down into the ground, and a weight at its other end.
 *
 * It nods once in 2.56 s, a step each 40 ms. An animation for a Player. 3 bytes
 * of RAM and a byte of padding on a processor of 32 bits. In flash DrawLine()
 * and Sine() with its table of 65 bytes, unless the sketch has them.
 */
class Pumpjack {
 public:
  /*!
   * \brief Makes the effect, which steps each `milliseconds_per_step`.
   *
   * \param[in] milliseconds_per_step The time of a step, its own 40 ms where
   *                                  left out; 0 for a step at each
   *                                  Player::Update() but the first.
   */
  explicit Pumpjack(uint16_t milliseconds_per_step =
                        internal::PumpjackSettings::kMillisecondsPerStep);

  /*! \brief Lets the beam nod on. */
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
  uint8_t angle_{0u};
  uint16_t milliseconds_per_step_;
};

}  // namespace ledcube

#endif  // LEDCUBE_SRC_LEDCUBE_EFFECT_PUMPJACK_H_
