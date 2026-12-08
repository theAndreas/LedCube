// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

/*!
 * \file
 * \brief BouncingBall, a ball that falls and bounces, each time lower.
 */

#ifndef LEDCUBE_SRC_LEDCUBE_EFFECT_BOUNCINGBALL_H_
#define LEDCUBE_SRC_LEDCUBE_EFFECT_BOUNCINGBALL_H_

#include <stdint.h>

#include "ledcube/Frame.h"

namespace ledcube {

/*!
 * \brief A small ball, the 2 x 2 x 2 voxels about the central axis, that falls
 *        from the top under gravity and bounces off the bottom, each time a
 *        little lower, until it comes to rest.
 *
 * In whole numbers, a voxel 64 parts: its speed grows by a part each step of
 * 20 ms, and it bounces off at three quarters of the speed it hit with, so
 * that each bounce rises about half as high as the one before. It hits the
 * bottom after 28 steps, bounces twice, and comes to rest, done, after 98,
 * 2 s, once a bounce would be too slow to rise a voxel. A Playlist entry's runs
 * repeat it. An animation, as Animation.h says, for a Player. 4 bytes of RAM.
 */
class BouncingBall {
 public:
  /*! \brief Moves the ball a step on; once done, it stays at rest. */
  void Step();

  /*!
   * \brief Draws the ball on `frame`, which it darkens first.
   *
   * \param[in,out] frame The frame to draw on.
   */
  void Draw(Frame& frame) const;

  /*! \brief Returns whether it has come to rest on the bottom. */
  bool IsDone() const { return done_; }

  /*! \brief Returns the time of a step, 20 ms. */
  static constexpr uint16_t GetMillisecondsPerStep() {
    return kMillisecondsPerStep;
  }

 private:
  static constexpr uint16_t kMillisecondsPerStep{20u};
  // The parts of a voxel in which it moves, and the height of the ball's
  // bottom at the start, the top layer but one.
  static constexpr int16_t kPartsPerVoxel{64};
  static constexpr int16_t kStart{6 * kPartsPerVoxel};

  void Bounce();

  // The height of the ball's bottom above the bottom layer, and its speed
  // upward, in 64ths of a voxel and of a voxel a step: at most 28, as fast as
  // it falls from the top, within a byte.
  int16_t height_{kStart};
  int8_t speed_{0};
  bool done_{false};
};

}  // namespace ledcube

#endif  // LEDCUBE_SRC_LEDCUBE_EFFECT_BOUNCINGBALL_H_
