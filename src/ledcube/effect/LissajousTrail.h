// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

/*!
 * \file
 * \brief LissajousTrail, a point on a Lissajous curve, with a trail.
 */

#ifndef LEDCUBE_SRC_LEDCUBE_EFFECT_LISSAJOUSTRAIL_H_
#define LEDCUBE_SRC_LEDCUBE_EFFECT_LISSAJOUSTRAIL_H_

#include <stdint.h>

#include "ledcube/Frame.h"

namespace ledcube {

/*! \cond */
namespace internal {

/*
 * The configuration of LissajousTrail: a value is changed here, and the class's
 * block and docs/effects.md with it. A static_assert checks the bound of each
 * value that has one, beside it, or in the source file where the bound needs
 * the constants of that file.
 */
struct LissajousTrailSettings {
  static constexpr uint16_t kMillisecondsPerStep{40u};
  // The part of a round the point moves on a step, in 256ths.
  static constexpr uint8_t kPhasePerStep{2u};
  // The point and the points of its trail.
  static constexpr uint8_t kPoints{24u};
};

}  // namespace internal
/*! \endcond */

/*!
 * \brief A point that runs along a Lissajous curve through the cube, with a
 *        trail behind it.
 *
 * It swings three times along x, four times along y and five times along z in a
 * round of 5.12 s; its trail is where it was at the 23 steps before. An
 * animation for a Player. 3 bytes of RAM. In flash Sine() with its table of 65
 * bytes, unless the sketch has it.
 */
class LissajousTrail {
 public:
  /*!
   * \brief Makes the effect, which steps each `milliseconds_per_step`.
   *
   * \param[in] milliseconds_per_step The time of a step, its own 40 ms where
   *                                  left out; 0 for a step at each
   *                                  Player::Update() but the first.
   */
  explicit LissajousTrail(
      uint16_t milliseconds_per_step =
          internal::LissajousTrailSettings::kMillisecondsPerStep);

  /*!
   * \brief Moves the point on by a step.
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
  // The part of a round gone by, in 256ths.
  uint8_t phase_{0u};
  uint16_t milliseconds_per_step_;
};

}  // namespace ledcube

#endif  // LEDCUBE_SRC_LEDCUBE_EFFECT_LISSAJOUSTRAIL_H_
