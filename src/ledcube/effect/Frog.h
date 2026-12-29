// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

/*!
 * \file
 * \brief Frog, a frog that leaps from leaf to leaf and catches a fly.
 */

#ifndef LEDCUBE_SRC_LEDCUBE_EFFECT_FROG_H_
#define LEDCUBE_SRC_LEDCUBE_EFFECT_FROG_H_

#include <stdint.h>

#include "ledcube/Frame.h"

namespace ledcube {

/*! \cond */
namespace internal {

/*
 * The configuration of Frog: a value is changed here, and the class's
 * block and docs/effects.md with it. A static_assert checks the bound of each
 * value that has one, beside it, or in the source file where the bound needs
 * the constants of that file.
 */
struct FrogSettings {
  static constexpr uint16_t kMillisecondsPerStep{60u};
  // The steps in which it sits on a leaf before it leaps, and in which it is in
  // the air.
  static constexpr uint8_t kSitSteps{16u};
  static constexpr uint8_t kLeapSteps{16u};
  static_assert(kLeapSteps > 0u, "a leap that takes time");
  // The steps in which it waits for the fly after its round, and in which it
  // swallows it.
  static constexpr uint8_t kLurkSteps{12u};
  static constexpr uint8_t kSwallowSteps{12u};
  // In 256ths of a turn: how far the fly goes round on a step.
  static constexpr uint8_t kFlyPerStep{6u};
};

}  // namespace internal
/*! \endcond */

/*!
 * \brief A frog that leaps round a pond from leaf to leaf, and catches a fly
 *        with its tongue after each round.
 *
 * It sits on a leaf for 0.96 s and leaps to the next within as long, over four
 * leaves, while the fly circles above it three times. Then the frog lurks for
 * 0.72 s, puts out its tongue and swallows the fly. After 9.6 s it starts anew,
 * and another fly comes, a step each 60 ms. An animation for a Player. 3 bytes
 * of RAM and a byte of padding on a processor of 32 bits. In flash DrawBox(),
 * Rotate() and Sine() with its table of 65 bytes, unless the sketch
 * has them.
 */
class Frog {
 public:
  /*!
   * \brief Makes the effect, which steps each `milliseconds_per_step`.
   *
   * \param[in] milliseconds_per_step The time of a step, its own 60 ms where
   *                                  left out; 0 for a step at each
   *                                  Player::Update() but the first.
   */
  explicit Frog(uint16_t milliseconds_per_step =
                    internal::FrogSettings::kMillisecondsPerStep);

  /*! \brief Sits, leaps on or puts out its tongue. */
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

#endif  // LEDCUBE_SRC_LEDCUBE_EFFECT_FROG_H_
