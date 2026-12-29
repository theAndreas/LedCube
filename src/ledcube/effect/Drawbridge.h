// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

/*!
 * \file
 * \brief Drawbridge, a drawbridge that is let down for a rider.
 */

#ifndef LEDCUBE_SRC_LEDCUBE_EFFECT_DRAWBRIDGE_H_
#define LEDCUBE_SRC_LEDCUBE_EFFECT_DRAWBRIDGE_H_

#include <stdint.h>

#include "ledcube/Frame.h"

namespace ledcube {

/*! \cond */
namespace internal {

/*
 * The configuration of Drawbridge: a value is changed here, and the class's
 * block and docs/effects.md with it. A static_assert checks the bound of each
 * value that has one, beside it, or in the source file where the bound needs
 * the constants of that file.
 */
struct DrawbridgeSettings {
  static constexpr uint16_t kMillisecondsPerStep{40u};
  // The steps in which it stays up, is let down, or drawn up; in which the
  // rider crosses it; and in which it stays down after that.
  static constexpr uint8_t kUpSteps{32u};
  static constexpr uint8_t kMoveSteps{48u};
  static constexpr uint8_t kCrossSteps{96u};
  static constexpr uint8_t kDownSteps{32u};
  static_assert((kMoveSteps > 0u) && (kCrossSteps > 0u),
                "a bridge and a rider that take time");
  // The steps of a round: as many as their counter counts, which begins anew.
  static constexpr uint16_t kStepsPerRound{256u};
  static_assert((kUpSteps + (2u * kMoveSteps) + kCrossSteps + kDownSteps) ==
                    kStepsPerRound,
                "a round as long as the counter of its steps");
  // The steps in which the water of the moat drifts by a voxel.
  static constexpr uint8_t kDriftSteps{8u};
  static_assert(kDriftSteps > 0u, "a water that moves");
};

}  // namespace internal
/*! \endcond */

/*!
 * \brief A drawbridge between the two towers of a gate: it is let down over the
 *        moat on its chains, a rider crosses it, and it is drawn up again.
 *
 * It stays up for 1.28 s and is let down within 1.92 s. The rider needs 3.84 s
 * from the bank to the gate; 1.28 s later the bridge is drawn up, again within
 * 1.92 s: 10.24 s in all, a step each 40 ms. An animation for a Player. 3 bytes
 * of RAM and a byte of padding on a processor of 32 bits. In flash DrawBox(),
 * DrawLine() and Sine() with its table of 65 bytes, unless the sketch has them.
 */
class Drawbridge {
 public:
  /*!
   * \brief Makes the effect, which steps each `milliseconds_per_step`.
   *
   * \param[in] milliseconds_per_step The time of a step, its own 40 ms where
   *                                  left out; 0 for a step at each
   *                                  Player::Update() but the first.
   */
  explicit Drawbridge(uint16_t milliseconds_per_step =
                          internal::DrawbridgeSettings::kMillisecondsPerStep);

  /*! \brief Moves the bridge, the rider and the water on. */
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

#endif  // LEDCUBE_SRC_LEDCUBE_EFFECT_DRAWBRIDGE_H_
