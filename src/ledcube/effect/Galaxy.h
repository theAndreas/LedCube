// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later
/*!
 * \file
 * \brief Galaxy, a galaxy of two spiral arms that turns.
 */

#ifndef LEDCUBE_SRC_LEDCUBE_EFFECT_GALAXY_H_
#define LEDCUBE_SRC_LEDCUBE_EFFECT_GALAXY_H_

#include <stdint.h>

#include "ledcube/Frame.h"

namespace ledcube {

/*! \cond */
namespace internal {

/*
 * The configuration of Galaxy: a value is changed here, and the class's block
 * and docs/effects.md with it. A static_assert checks the bound of each value
 * that has one, beside it, or in the source file where the bound needs the
 * constants of that file.
 */
struct GalaxySettings {
  static constexpr uint16_t kMillisecondsPerStep{40u};
  // The part of a turn it turns on a step, in 256ths.
  static constexpr uint8_t kTurnPerStep{3u};
  // The steps after which the side it leans to has moved on by a 256th of a
  // turn.
  static constexpr uint8_t kStepsPerLean{4u};
};

}  // namespace internal
/*! \endcond */

/*!
 * \brief A galaxy: two spiral arms that turn about a bright core.
 *
 * The core is the eight voxels in the middle. The arms wind half a turn out to
 * the faces and trail behind as they turn, once each 3.4 s. The galaxy leans,
 * and the side it leans to moves round once each 41 s. A step each 40 ms. An
 * animation for a Player. 4 bytes of RAM. In flash Sine() with its table of 65
 * bytes, unless the sketch has it.
 */
class Galaxy {
 public:
  /*!
   * \brief Makes the effect, which steps each `milliseconds_per_step`.
   *
   * \param[in] milliseconds_per_step The time of a step, its own 40 ms where
   *                                  left out; 0 for a step at each
   *                                  Player::Update() but the first.
   */
  explicit Galaxy(uint16_t milliseconds_per_step =
                      internal::GalaxySettings::kMillisecondsPerStep);

  /*!
   * \brief Turns the galaxy on.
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
  // The steps gone by, which wrap around with the turn and the lean.
  uint16_t step_{0u};
  uint16_t milliseconds_per_step_;
};

}  // namespace ledcube

#endif  // LEDCUBE_SRC_LEDCUBE_EFFECT_GALAXY_H_
