// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

/*!
 * \file
 * \brief LavaLamp, blobs of wax that rise and sink in a lamp.
 */

#ifndef LEDCUBE_SRC_LEDCUBE_EFFECT_LAVALAMP_H_
#define LEDCUBE_SRC_LEDCUBE_EFFECT_LAVALAMP_H_

#include <stdint.h>

#include "ledcube/Frame.h"

namespace ledcube {

/*! \cond */
namespace internal {

/*
 * The configuration of LavaLamp: a value is changed here, and the class's
 * block and docs/effects.md with it. A static_assert checks the bound of each
 * value that has one, beside it, or in the source file where the bound needs
 * the constants of that file.
 */
struct LavaLampSettings {
  static constexpr uint16_t kMillisecondsPerStep{60u};
  // In 256ths of its way up and down again: how far each blob goes on a step.
  static constexpr uint8_t kLargeSpeed{1u};
  static constexpr uint8_t kMediumSpeed{2u};
  static constexpr uint8_t kSmallSpeed{3u};
  static constexpr uint8_t kFastest{127u};
  static_assert((kLargeSpeed <= kFastest) && (kMediumSpeed <= kFastest) &&
                    (kSmallSpeed <= kFastest),
                "a way of 255 steps that fits an int of 16 bits");
};

}  // namespace internal
/*! \endcond */

/*!
 * \brief A lava lamp: three blobs of wax that part from the pool at the bottom,
 *        rise, cool at the top and sink again.
 *
 * The blobs are of different sizes and speeds: the largest is up and down again
 * within 15.36 s, the others two and three times in that time, a step each 60
 * ms. Where they meet they flow into one another. An animation for a Player. 3
 * bytes of RAM and a byte of padding on a processor of 32 bits. In flash
 * DrawCircle() and Sine() with its table of 65 bytes, unless the sketch has
 * them.
 */
class LavaLamp {
 public:
  /*!
   * \brief Makes the effect, which steps each `milliseconds_per_step`.
   *
   * \param[in] milliseconds_per_step The time of a step, its own 60 ms where
   *                                  left out; 0 for a step at each
   *                                  Player::Update() but the first.
   */
  explicit LavaLamp(uint16_t milliseconds_per_step =
                        internal::LavaLampSettings::kMillisecondsPerStep);

  /*! \brief Lets the wax flow on. */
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

#endif  // LEDCUBE_SRC_LEDCUBE_EFFECT_LAVALAMP_H_
