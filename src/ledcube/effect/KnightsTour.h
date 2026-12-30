// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

/*!
 * \file
 * \brief KnightsTour, a chess knight that visits each field once.
 */

#ifndef LEDCUBE_SRC_LEDCUBE_EFFECT_KNIGHTSTOUR_H_
#define LEDCUBE_SRC_LEDCUBE_EFFECT_KNIGHTSTOUR_H_

#include <stdint.h>

#include "ledcube/Frame.h"

namespace ledcube {

/*! \cond */
namespace internal {

/*
 * The configuration of KnightsTour: a value is changed here, and the class's
 * block and docs/effects.md with it. A static_assert checks the bound of each
 * value that has one, beside it, or in the source file where the bound needs
 * the constants of that file.
 */
struct KnightsTourSettings {
  static constexpr uint16_t kMillisecondsPerStep{50u};
  // The steps in which the knight rests on a field and leaps to the next.
  static constexpr uint8_t kRestSteps{4u};
  static constexpr uint8_t kLeapSteps{4u};
  static_assert(kLeapSteps > 0u, "a leap that takes time");
};

}  // namespace internal
/*! \endcond */

/*!
 * \brief The knight's tour: a chess knight leaps over a board of 8 x 8 fields
 *        and visits each one once, and the field it left last leads back to the
 *        first.
 *
 * A field is lit once the knight has been there, until the whole floor of the
 * cube is; on a second tour the knight puts them out again. A leap takes 0.4 s
 * with the rest before it, a tour 25.6 s, a step each 50 ms. An animation for a
 * Player. 4 bytes of RAM. In flash a table of 64 bytes.
 */
class KnightsTour {
 public:
  /*!
   * \brief Makes the effect, which steps each `milliseconds_per_step`.
   *
   * \param[in] milliseconds_per_step The time of a step, its own 50 ms where
   *                                  left out; 0 for a step at each
   *                                  Player::Update() but the first.
   */
  explicit KnightsTour(uint16_t milliseconds_per_step =
                           internal::KnightsTourSettings::kMillisecondsPerStep);

  /*! \brief Lets the knight rest or leap on. */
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
  // The leap of the two tours, 0 to 127, and the step of the leap.
  uint8_t leap_{0u};
  uint8_t step_{0u};
  uint16_t milliseconds_per_step_;
};

}  // namespace ledcube

#endif  // LEDCUBE_SRC_LEDCUBE_EFFECT_KNIGHTSTOUR_H_
