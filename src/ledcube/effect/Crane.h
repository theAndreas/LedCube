// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

/*!
 * \file
 * \brief Crane, a crane that moves a load from place to place.
 */

#ifndef LEDCUBE_SRC_LEDCUBE_EFFECT_CRANE_H_
#define LEDCUBE_SRC_LEDCUBE_EFFECT_CRANE_H_

#include <stdint.h>

#include "ledcube/Frame.h"

namespace ledcube {

/*! \cond */
namespace internal {

/*
 * The configuration of Crane: a value is changed here, and the class's
 * block and docs/effects.md with it. A static_assert checks the bound of each
 * value that has one, beside it, or in the source file where the bound needs
 * the constants of that file.
 */
struct CraneSettings {
  static constexpr uint16_t kMillisecondsPerStep{40u};
  // The steps it takes to lift the load, to turn, and to set the load down, and
  // those it then rests.
  static constexpr uint8_t kLiftSteps{40u};
  static constexpr uint8_t kTurnSteps{96u};
  static constexpr uint8_t kRestSteps{16u};
  static_assert((kLiftSteps > 0u) && (kTurnSteps > 0u), "a crane that moves");
  // In 256ths of a turn: how far it turns on a step.
  static constexpr uint8_t kAnglePerStep{1u};
};

}  // namespace internal
/*! \endcond */

/*!
 * \brief A tower crane that lifts a load off the floor, turns, and sets it down
 *        at another place, on and on.
 *
 * It lifts the load within 1.6 s, turns by three eighths of a turn within 3.84
 * s, sets the load down within 1.6 s and rests for 0.64 s, a step each 40 ms.
 * An animation for a Player. 4 bytes of RAM. In flash DrawLine(), DrawBox() and
 * Sine() with its table of 65 bytes, unless the sketch has them.
 */
class Crane {
 public:
  /*!
   * \brief Makes the effect, which steps each `milliseconds_per_step`.
   *
   * \param[in] milliseconds_per_step The time of a step, its own 40 ms where
   *                                  left out; 0 for a step at each
   *                                  Player::Update() but the first.
   */
  explicit Crane(uint16_t milliseconds_per_step =
                     internal::CraneSettings::kMillisecondsPerStep);

  /*!
   * \brief Moves the load on; at the end of the rest, starts to lift it again.
   */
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
  // Where the jib points, and the step of the move.
  uint8_t angle_{0u};
  uint8_t step_{0u};
  uint16_t milliseconds_per_step_;
};

}  // namespace ledcube

#endif  // LEDCUBE_SRC_LEDCUBE_EFFECT_CRANE_H_
