// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

/*!
 * \file
 * \brief TorusKnot, a point on a knot about a torus, with a trail.
 */

#ifndef LEDCUBE_SRC_LEDCUBE_EFFECT_TORUSKNOT_H_
#define LEDCUBE_SRC_LEDCUBE_EFFECT_TORUSKNOT_H_

#include <stdint.h>

#include "ledcube/Frame.h"

namespace ledcube {

/*! \cond */
namespace internal {

/*
 * The configuration of TorusKnot: a value is changed here, and the class's
 * block and docs/effects.md with it. A static_assert checks the bound of each
 * value that has one, beside it, or in the source file where the bound needs
 * the constants of that file.
 */
struct TorusKnotSettings {
  static constexpr uint16_t kMillisecondsPerStep{40u};
  // The part of the knot the point moves on a step, in 256ths.
  static constexpr uint8_t kPhasePerStep{2u};
  static_assert(kPhasePerStep > 0u, "a point that runs");
  // The part of a turn the knot turns on a step, in 256ths.
  static constexpr uint8_t kTurnPerStep{1u};
  // The point and the points of its trail.
  static constexpr uint8_t kPoints{48u};
  static_assert(kPoints > 0u, "a point to be seen");
};

}  // namespace internal
/*! \endcond */

/*!
 * \brief A point that runs along a trefoil knot, wound about a torus, with a
 *        trail behind it.
 *
 * In 5.12 s it runs twice around the central axis and three times through the
 * hole of the torus, whose four columns in the middle stay dark; its trail is
 * where the knot has it at the 47 steps before. The knot turns about the axis
 * meanwhile, once each 10.24 s. An animation for a Player. 3 bytes of RAM. In
 * flash Sine() with its table of 65 bytes, unless the sketch has it.
 */
class TorusKnot {
 public:
  /*!
   * \brief Makes the effect, which steps each `milliseconds_per_step`.
   *
   * \param[in] milliseconds_per_step The time of a step, its own 40 ms where
   *                                  left out; 0 for a step at each
   *                                  Player::Update() but the first.
   */
  explicit TorusKnot(uint16_t milliseconds_per_step =
                         internal::TorusKnotSettings::kMillisecondsPerStep);

  /*!
   * \brief Moves the point on by a step, and turns the knot.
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
  // The steps gone by, which wrap around with the turn of the knot.
  uint8_t step_{0u};
  uint16_t milliseconds_per_step_;
};

}  // namespace ledcube

#endif  // LEDCUBE_SRC_LEDCUBE_EFFECT_TORUSKNOT_H_
