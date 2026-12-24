// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

/*!
 * \file
 * \brief Splash, a drop that falls and splashes a ring at the bottom.
 */

#ifndef LEDCUBE_SRC_LEDCUBE_EFFECT_SPLASH_H_
#define LEDCUBE_SRC_LEDCUBE_EFFECT_SPLASH_H_

#include <stdint.h>

#include "ledcube/Frame.h"

namespace ledcube {

/*! \cond */
namespace internal {

/*
 * The configuration of Splash: a value is changed here, and the class's block
 * and docs/effects.md with it. A static_assert checks the bound of each value
 * that has one, beside it, or in the source file where the bound needs the
 * constants of that file.
 */
struct SplashSettings {
  static constexpr uint16_t kMillisecondsPerStep{60u};
  // The rings that spread once the drop has fallen, a step each.
  static constexpr uint8_t kRings{3u};
  // The first ring's radius, in half voxels, and how much each next one grows.
  static constexpr uint8_t kFirstRadius{5u};
  static constexpr uint8_t kRadiusPerStep{2u};
};

}  // namespace internal
/*! \endcond */

/*!
 * \brief A drop, the 2 x 2 voxels about the central axis, that falls from the
 *        top layer to the bottom, and where it hits, a ring that spreads out
 *        across the bottom layer.
 *
 * 8 steps for the drop, then rings of radius 5, 7 and 9 half voxels; done
 * dark after 11 steps, 0.66 s. An animation for a Player. 3 bytes of RAM; in
 * flash DrawBox() and DrawCircle().
 */
class Splash {
 public:
  /*!
   * \brief Makes the effect, which steps each `milliseconds_per_step`.
   *
   * \param[in] milliseconds_per_step The time of a step, its own 60 ms where
   *                                  left out; 0 for a step at each
   *                                  Player::Update() but the first.
   */
  explicit Splash(uint16_t milliseconds_per_step =
                      internal::SplashSettings::kMillisecondsPerStep);

  /*! \brief Lets the drop fall, or the ring spread; once done, stays dark. */
  void Step();

  /*!
   * \brief Draws the drop or the ring on `frame`, which it darkens first.
   *
   * \param[in,out] frame The frame to draw on.
   */
  void Draw(Frame& frame) const;

  /*! \brief Returns whether the ring has spread out and gone. */
  bool IsDone() const;

  /*! \brief Returns the time of a step, as it was made with. */
  uint16_t GetMillisecondsPerStep() const { return milliseconds_per_step_; }

 private:
  // The steps made: the drop falls through 0 to 7, the ring spreads at 8 to
  // 10, and at 11 it is done.
  uint8_t steps_{0u};
  uint16_t milliseconds_per_step_;
};

}  // namespace ledcube

#endif  // LEDCUBE_SRC_LEDCUBE_EFFECT_SPLASH_H_
