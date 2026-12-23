// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

/*!
 * \file
 * \brief BouncingBall, a ball that falls and bounces, each time lower.
 */

#ifndef LEDCUBE_SRC_LEDCUBE_EFFECT_BOUNCINGBALL_H_
#define LEDCUBE_SRC_LEDCUBE_EFFECT_BOUNCINGBALL_H_

#include <Utl.h>
#include <stdint.h>
#include <utl/limits.h>

#include "ledcube/Frame.h"

namespace ledcube {

/*! \cond */
namespace internal {

/*
 * The configuration of BouncingBall: a value is changed here, and the class's
 * block and the README with it. A static_assert checks the bound of each value
 * that has one, beside it, or in the source file where the bound needs the
 * constants of that file.
 */
struct BouncingBallSettings {
  static constexpr uint16_t kMillisecondsPerStep{20u};
  // The parts of a voxel in which it moves, and the height of the ball's
  // bottom at the start, the top layer but one.
  static constexpr int16_t kPartsPerVoxel{64};
  static constexpr int16_t kStart{6 * kPartsPerVoxel};
  static_assert((kStart >= 0) && (kStart < (kLastCoordinate * kPartsPerVoxel)),
                "a ball whose top starts within the cube");
  // The speed it gains a step, and the slowest bounce: one of speed v rises
  // v * (v - 1) / 2 parts, so one of less than 12 would rise under a voxel.
  static constexpr int8_t kGravity{1};
  static constexpr int8_t kSlowestBounce{12};
  static_assert(kGravity > 0, "a ball that falls");
  /*
   * A bounce faster than the gravity rises and hits the bottom again at most
   * as fast as it left, so that what it keeps of it is slower; one at most as
   * fast would hit it again at once, at kGravity less its speed, which may be
   * kept as fast again and again.
   */
  static_assert(kSlowestBounce > kGravity,
                "a bounce that comes back slower, so that it is done");
  // The speed it keeps of the one it hit with, 3 / 4.
  static constexpr int8_t kKept{3};
  static constexpr int8_t kOf{4};
  static_assert((kKept >= 0) && (kKept < kOf),
                "speed lost at each bounce, so that it is done");
  /*
   * The steps of the fastest fall an int8_t holds, at -128, and the parts it
   * falls in them: the ball falls k * kGravity parts at step k, so from kStart
   * at most it hits the bottom by then. Each bounce after it is slower.
   */
  static constexpr int16_t kFastestSteps{-utl::numeric_limits<int8_t>::Min() /
                                         kGravity};
  static constexpr int32_t kFastestFall{
      (int32_t{kGravity} * kFastestSteps * (kFastestSteps + 1)) / 2};
  static_assert(kStart <= kFastestFall, "a fall whose speed an int8_t holds");
};

}  // namespace internal
/*! \endcond */

/*!
 * \brief A small ball, the 2 x 2 x 2 voxels about the central axis, that falls
 *        from the top under gravity and bounces off the bottom, each time a
 *        little lower, until it comes to rest.
 *
 * It bounces off at three quarters of the speed it hit with, so that each
 * bounce rises about half as high as the one before. It hits the bottom after
 * 28 steps, bounces twice, and comes to rest after 98, 2 s, once a bounce
 * would be too slow to rise a voxel. An animation for a Player. 6 bytes of
 * RAM.
 */
class BouncingBall {
 public:
  /*! \brief Makes the effect, which steps each 20 ms. */
  BouncingBall() = default;

  /*!
   * \brief Makes the effect, which steps each `milliseconds_per_step`.
   *
   * \param[in] milliseconds_per_step The time of a step; 0 for a step at each
   *                                  Player::Update() but the first.
   */
  explicit BouncingBall(uint16_t milliseconds_per_step);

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

  /*! \brief Returns the time of a step, as it was made with. */
  uint16_t GetMillisecondsPerStep() const { return milliseconds_per_step_; }

 private:
  void Bounce();

  /*
   * The height of the ball's bottom above the bottom layer, and its speed
   * upward, in 64ths of a voxel and of a voxel a step: at most 28, as fast as
   * it falls from the top, within a byte.
   */
  int16_t height_{internal::BouncingBallSettings::kStart};
  int8_t speed_{0};
  bool done_{false};
  uint16_t milliseconds_per_step_{
      internal::BouncingBallSettings::kMillisecondsPerStep};
};

}  // namespace ledcube

#endif  // LEDCUBE_SRC_LEDCUBE_EFFECT_BOUNCINGBALL_H_
