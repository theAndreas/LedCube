// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

/*!
 * \file
 * \brief Bird, a bird that beats its wings and circles.
 */

#ifndef LEDCUBE_SRC_LEDCUBE_EFFECT_BIRD_H_
#define LEDCUBE_SRC_LEDCUBE_EFFECT_BIRD_H_

#include <Utl.h>
#include <stdint.h>

#include "ledcube/Frame.h"

namespace ledcube {

/*! \cond */
namespace internal {

/*
 * The configuration of Bird: a value is changed here, and the class's block
 * and docs/effects.md with it. A static_assert checks the bound of each value
 * that has one, beside it, or in the source file where the bound needs the
 * constants of that file.
 */
struct BirdSettings {
  static constexpr uint16_t kMillisecondsPerStep{40u};
  // The part of a circle it flies a step, in 256ths.
  static constexpr uint8_t kAnglePerStep{3u};
  static_assert(kAnglePerStep > 0u, "a bird that circles");
  // The part of a beat of its wings a step, in 256ths.
  static constexpr uint8_t kBeatPerStep{16u};
  static_assert(kBeatPerStep > 0u, "a bird that beats its wings");
};

}  // namespace internal
/*! \endcond */

/*!
 * \brief A bird that beats its wings and circles in the middle of the cube, on
 *        and on.
 *
 * It flies counterclockwise, seen from above, about the central axis, a circle
 * each 3.41 s, and beats its wings once each 0.64 s: their tips swing between
 * layer 1 and layer 7, and its body the other way, between layer 5 and layer 3.
 * An animation for a Player. 3 bytes of RAM. In flash Sine() with its table of
 * 65 bytes, unless the sketch has it.
 */
class Bird {
 public:
  /*!
   * \brief Makes the effect, which steps each `milliseconds_per_step`.
   *
   * \param[in] milliseconds_per_step The time of a step, its own 40 ms where
   *                                  left out; 0 for a step at each
   *                                  Player::Update() but the first.
   */
  explicit Bird(uint16_t milliseconds_per_step =
                    internal::BirdSettings::kMillisecondsPerStep);

  /*! \brief Flies on by a step, and beats its wings by one. */
  void Step();

  /*!
   * \brief Draws the bird on `frame`, which it darkens first.
   *
   * \param[in,out] frame The frame to draw on.
   */
  void Draw(Frame& frame) const;

  /*! \brief Returns false: it runs on and on. */
  static constexpr bool IsDone() { return false; }

  /*! \brief Returns the time of a step, as it was made with. */
  uint16_t GetMillisecondsPerStep() const { return milliseconds_per_step_; }

 private:
  // The steps gone by, of 256, after which both the circles and the beats come
  // round.
  uint8_t step_{0u};
  uint16_t milliseconds_per_step_;
};

}  // namespace ledcube

#endif  // LEDCUBE_SRC_LEDCUBE_EFFECT_BIRD_H_
