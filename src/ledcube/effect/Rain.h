// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

/*!
 * \file
 * \brief Rain, drops that fall through the cube.
 */

#ifndef LEDCUBE_SRC_LEDCUBE_EFFECT_RAIN_H_
#define LEDCUBE_SRC_LEDCUBE_EFFECT_RAIN_H_

#include <stdint.h>

#include "ledcube/Frame.h"
#include "ledcube/effect/Drops.h"

namespace ledcube {

/*! \cond */
namespace internal {

/*
 * The configuration of Rain: a value is changed here, and the class's block and
 * docs/effects.md with it. A static_assert checks the bound of each value that
 * has one, beside it, or in the source file where the bound needs the constants
 * of that file.
 */
struct RainSettings {
  static constexpr uint16_t kMillisecondsPerStep{60u};
};

}  // namespace internal
/*! \endcond */

/*!
 * \brief Twelve drops that fall through the cube, a voxel each, a layer a step,
 *        and come in again at the top of another column once they reached the
 *        bottom.
 *
 * Each drop waits 1 to 8 steps above the cube before it comes in, so that
 * they fall at different times, in columns of chance from the generator that
 * SeedEffects() seeds. An animation for a Player. 27 bytes of RAM, 2 a drop.
 */
class Rain {
 public:
  /*!
   * \brief Makes the effect, which steps each `milliseconds_per_step`.
   *
   * \param[in] milliseconds_per_step The time of a step, its own 60 ms where
   *                                  left out; 0 for a step at each
   *                                  Player::Update() but the first.
   */
  explicit Rain(uint16_t milliseconds_per_step =
                    internal::RainSettings::kMillisecondsPerStep);

  /*!
   * \brief Lets each drop fall a layer, or come in again after the bottom; at
   *        the first step, puts each above a column of chance first.
   */
  void Step();

  /*!
   * \brief Draws the drops in the cube on `frame`, which it darkens first.
   *
   * \param[in,out] frame The frame to draw on.
   */
  void Draw(Frame& frame) const;

  /*! \brief Returns false: rain falls on and on. */
  static constexpr bool IsDone() { return false; }

  /*! \brief Returns the time of a step, as it was made with. */
  uint16_t GetMillisecondsPerStep() const { return milliseconds_per_step_; }

 private:
  internal::Drops drops_{};
  uint16_t milliseconds_per_step_;
};

}  // namespace ledcube

#endif  // LEDCUBE_SRC_LEDCUBE_EFFECT_RAIN_H_
