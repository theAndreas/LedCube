// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

/*!
 * \file
 * \brief Chick, a chick that hatches from its egg.
 */

#ifndef LEDCUBE_SRC_LEDCUBE_EFFECT_CHICK_H_
#define LEDCUBE_SRC_LEDCUBE_EFFECT_CHICK_H_

#include <stdint.h>

#include "ledcube/Frame.h"

namespace ledcube {

/*! \cond */
namespace internal {

/*
 * The configuration of Chick: a value is changed here, and the class's
 * block and docs/effects.md with it. A static_assert checks the bound of each
 * value that has one, beside it, or in the source file where the bound needs
 * the constants of that file.
 */
struct ChickSettings {
  static constexpr uint16_t kMillisecondsPerStep{50u};
  // The steps in which the egg lies still, wobbles and cracks.
  static constexpr uint8_t kStillSteps{24u};
  static constexpr uint8_t kWobbleSteps{64u};
  static constexpr uint8_t kCrackSteps{32u};
  // The steps in which the lid rises by a layer, and those in which a layer of
  // the rest of the shell falls off.
  static constexpr uint8_t kLiftSteps{8u};
  static constexpr uint8_t kShellSteps{6u};
  static_assert((kWobbleSteps > 0u) && (kCrackSteps > 0u) &&
                    (kLiftSteps > 0u) && (kShellSteps > 0u),
                "an egg that takes time");
  // The steps the chick stands, and as many again in the air, for each hop.
  static constexpr uint8_t kHopSteps{8u};
  static constexpr uint8_t kHops{5u};
  static_assert(kHopSteps > 0u, "a chick that stands for a while");
  // How far the wobbling goes in a step, in 256ths of a swing to both sides.
  static constexpr uint8_t kWobblePerStep{16u};
  // The steps of a round: as many as their counter counts, which begins anew.
  static constexpr uint16_t kStepsPerRound{256u};
};

}  // namespace internal
/*! \endcond */

/*!
 * \brief A chick: an egg wobbles and cracks, the chick lifts its lid off, the
 *        shell falls away, and the chick hops about.
 *
 * The egg lies still for 1.2 s, its upper half wobbles four times within 3.2 s,
 * and it cracks round its middle within 1.6 s; the lid is off after 1.6 s and
 * the shell after 1.2 s, and the chick hops 5 times within 4 s: 12.8 s in all,
 * a step each 50 ms. An animation for a Player. 3 bytes of RAM and a byte of
 * padding on a processor of 32 bits. In flash DrawCircle(), DrawBox(),
 * ShiftForward(), ShiftBackward() and the table of Sine(), unless the sketch
 * has them.
 */
class Chick {
 public:
  /*!
   * \brief Makes the effect, which steps each `milliseconds_per_step`.
   *
   * \param[in] milliseconds_per_step The time of a step, its own 50 ms where
   *                                  left out; 0 for a step at each
   *                                  Player::Update() but the first.
   */
  explicit Chick(uint16_t milliseconds_per_step =
                     internal::ChickSettings::kMillisecondsPerStep);

  /*! \brief Lets the egg wobble or crack on, or the chick hop. */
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

#endif  // LEDCUBE_SRC_LEDCUBE_EFFECT_CHICK_H_
