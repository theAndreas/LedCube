// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

/*!
 * \file
 * \brief LoopingBall, a ball that leaves at the bottom and comes back at the
 *        top.
 */

#ifndef LEDCUBE_SRC_LEDCUBE_EFFECT_LOOPINGBALL_H_
#define LEDCUBE_SRC_LEDCUBE_EFFECT_LOOPINGBALL_H_

#include <stdint.h>

#include "ledcube/Frame.h"
#include "ledcube/effect/Bubbles.h"

namespace ledcube {

/*! \cond */
namespace internal {

/*
 * The configuration of LoopingBall: a value is changed here, and the class's
 * block and docs/effects.md with it. A static_assert checks the bound of each
 * value that has one, beside it, or in the source file where the bound needs
 * the constants of that file.
 */
struct LoopingBallSettings {
  static constexpr uint16_t kMillisecondsPerStep{70u};
};

}  // namespace internal
/*! \endcond */

/*!
 * \brief A ball of 2 x 2 x 2 voxels that falls through the cube, leaves at the
 *        bottom and comes back at the top, each time at another place.
 *
 * It falls a layer a step, 9 steps from top to top; it starts dark, above the
 * four columns about the axis, and comes in at places of chance after that. An
 * animation for a Player. 4 bytes of RAM.
 */
class LoopingBall {
 public:
  /*!
   * \brief Makes the effect, which steps each `milliseconds_per_step`.
   *
   * \param[in] milliseconds_per_step The time of a step, its own 70 ms where
   *                                  left out; 0 for a step at each
   *                                  Player::Update() but the first.
   */
  explicit LoopingBall(uint16_t milliseconds_per_step =
                           internal::LoopingBallSettings::kMillisecondsPerStep);

  /*!
   * \brief Lets the ball fall by a layer, or come back in the top layer.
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
  // It starts at the x and y of 3, above the top layer.
  internal::Bubble ball_{(3u * kLedsPerSide) + 3u, int8_t{kLedsPerSide}};
  uint16_t milliseconds_per_step_;
};

}  // namespace ledcube

#endif  // LEDCUBE_SRC_LEDCUBE_EFFECT_LOOPINGBALL_H_
