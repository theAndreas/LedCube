// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

/*!
 * \file
 * \brief Octopus, an octopus that waves its eight arms.
 */

#ifndef LEDCUBE_SRC_LEDCUBE_EFFECT_OCTOPUS_H_
#define LEDCUBE_SRC_LEDCUBE_EFFECT_OCTOPUS_H_

#include <stdint.h>

#include "ledcube/Frame.h"

namespace ledcube {

/*! \cond */
namespace internal {

/*
 * The configuration of Octopus: a value is changed here, and the class's
 * block and docs/effects.md with it. A static_assert checks the bound of each
 * value that has one, beside it, or in the source file where the bound needs
 * the constants of that file.
 */
struct OctopusSettings {
  static constexpr uint16_t kMillisecondsPerStep{50u};
  // In 256ths of a turn: how far the wave of the arms goes on on a step.
  static constexpr uint8_t kAnglePerStep{2u};
};

}  // namespace internal
/*! \endcond */

/*!
 * \brief An octopus: a round head with two dark eyes, and eight arms beneath it
 *        that wave, each out of step with the one beside it.
 *
 * Each arm reaches out and draws in, and swings from side to side, as the wave
 * runs down along it. It is back at its start after 6.4 s, a step each 50 ms.
 * An animation for a Player. 3 bytes of RAM and a byte of padding on a
 * processor of 32 bits. In flash DrawCircle() and Sine() with its table of 65
 * bytes, unless the sketch has them.
 */
class Octopus {
 public:
  /*!
   * \brief Makes the effect, which steps each `milliseconds_per_step`.
   *
   * \param[in] milliseconds_per_step The time of a step, its own 50 ms where
   *                                  left out; 0 for a step at each
   *                                  Player::Update() but the first.
   */
  explicit Octopus(uint16_t milliseconds_per_step =
                       internal::OctopusSettings::kMillisecondsPerStep);

  /*! \brief Lets the arms wave on. */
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

#endif  // LEDCUBE_SRC_LEDCUBE_EFFECT_OCTOPUS_H_
