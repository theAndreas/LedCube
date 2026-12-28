// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

/*!
 * \file
 * \brief FerrisWheel, a Ferris wheel whose cabins stay upright.
 */

#ifndef LEDCUBE_SRC_LEDCUBE_EFFECT_FERRISWHEEL_H_
#define LEDCUBE_SRC_LEDCUBE_EFFECT_FERRISWHEEL_H_

#include <stdint.h>

#include "ledcube/Frame.h"

namespace ledcube {

/*! \cond */
namespace internal {

/*
 * The configuration of FerrisWheel: a value is changed here, and the class's
 * block and docs/effects.md with it. A static_assert checks the bound of each
 * value that has one, beside it, or in the source file where the bound needs
 * the constants of that file.
 */
struct FerrisWheelSettings {
  static constexpr uint16_t kMillisecondsPerStep{40u};
  // The part of a turn it turns on a step, in 256ths.
  static constexpr uint8_t kTurnPerStep{1u};
  // Two cabins hang at the ends of a line of two spokes.
  static constexpr uint8_t kCabins{6u};
  static_assert(kCabins > 0u, "a wheel with cabins");
  static_assert((kCabins % 2u) == 0u, "a cabin opposite each");
};

}  // namespace internal
/*! \endcond */

/*!
 * \brief A Ferris wheel that turns, its six cabins always upright.
 *
 * It stands across x, to be seen from the front: two wheels of six spokes, the
 * cabins between them, 2 x 2 x 2 voxels each, and two legs before and behind. A
 * turn takes 10.2 s, a step 40 ms. An animation for a Player. 3 bytes of RAM.
 * In flash Sine() with its table of 65 bytes, unless the sketch has it.
 */
class FerrisWheel {
 public:
  /*!
   * \brief Makes the effect, which steps each `milliseconds_per_step`.
   *
   * \param[in] milliseconds_per_step The time of a step, its own 40 ms where
   *                                  left out; 0 for a step at each
   *                                  Player::Update() but the first.
   */
  explicit FerrisWheel(uint16_t milliseconds_per_step =
                           internal::FerrisWheelSettings::kMillisecondsPerStep);

  /*!
   * \brief Turns the wheel on.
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
  uint8_t angle_{0u};
  uint16_t milliseconds_per_step_;
};

}  // namespace ledcube

#endif  // LEDCUBE_SRC_LEDCUBE_EFFECT_FERRISWHEEL_H_
