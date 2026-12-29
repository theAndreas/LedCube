// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

/*!
 * \file
 * \brief Popcorn, grains that pop in a pan until it is full.
 */

#ifndef LEDCUBE_SRC_LEDCUBE_EFFECT_POPCORN_H_
#define LEDCUBE_SRC_LEDCUBE_EFFECT_POPCORN_H_

#include <stdint.h>

#include "ledcube/Frame.h"

namespace ledcube {

/*! \cond */
namespace internal {

/*
 * The configuration of Popcorn: a value is changed here, and the class's
 * block and docs/effects.md with it. A static_assert checks the bound of each
 * value that has one, beside it, or in the source file where the bound needs
 * the constants of that file.
 */
struct PopcornSettings {
  static constexpr uint16_t kMillisecondsPerStep{50u};
  // The steps from a grain to the next, and those in which one flies; in which
  // the pan stays full; and in which a layer of it is eaten.
  static constexpr uint8_t kStepsPerGrain{4u};
  static constexpr uint8_t kFlightSteps{16u};
  static constexpr uint8_t kFullSteps{24u};
  static constexpr uint8_t kEatSteps{8u};
  static_assert((kStepsPerGrain > 0u) && (kFlightSteps > 0u) &&
                    (kEatSteps > 0u),
                "grains that take time");
  static constexpr uint8_t kLongestFlight{64u};
  static_assert(kFlightSteps <= kLongestFlight,
                "an arc whose heights fit into an int of 16 bits");
  // The steps of a round: as many as their counter counts, which begins anew.
  static constexpr uint16_t kStepsPerRound{256u};
};

}  // namespace internal
/*! \endcond */

/*!
 * \brief Popcorn: the grains in a hot pan pop one after another, fly up in an
 *        arc and land on the heap, until the pan is full; then it is eaten.
 *
 * 48 grains pop within 9.6 s, one each 0.2 s and not quite evenly, and fly for
 * 0.8 s each. The heap is 4 x 4 voxels wide and 3 high; it stays whole for 1.8
 * s and is eaten from the top, a layer each 0.4 s: 12.8 s in all, a step each
 * 50 ms. An animation for a Player. 3 bytes of RAM and a byte of padding on a
 * processor of 32 bits. In flash DrawBox(), unless the sketch has it.
 */
class Popcorn {
 public:
  /*!
   * \brief Makes the effect, which steps each `milliseconds_per_step`.
   *
   * \param[in] milliseconds_per_step The time of a step, its own 50 ms where
   *                                  left out; 0 for a step at each
   *                                  Player::Update() but the first.
   */
  explicit Popcorn(uint16_t milliseconds_per_step =
                       internal::PopcornSettings::kMillisecondsPerStep);

  /*! \brief Lets the grains fly on and pop, or eats of them. */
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

#endif  // LEDCUBE_SRC_LEDCUBE_EFFECT_POPCORN_H_
