// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

/*!
 * \file
 * \brief Pong, a ball between two paddles on the left and the right face that
 *        follow it by themselves.
 */

#ifndef LEDCUBE_SRC_LEDCUBE_EFFECT_PONG_H_
#define LEDCUBE_SRC_LEDCUBE_EFFECT_PONG_H_

#include <stdint.h>

#include "ledcube/Frame.h"
#include "ledcube/effect/motion.h"

namespace ledcube {

/*! \cond */
namespace internal {

/*
 * The configuration of Pong: a value is changed here, and the class's block and
 * docs/effects.md with it. A static_assert checks the bound of each value that
 * has one, beside it, or in the source file where the bound needs the constants
 * of that file.
 */
struct PongSettings {
  static constexpr uint16_t kMillisecondsPerStep{40u};
  // The quarters of a voxel the ball flies a step toward a paddle.
  static constexpr uint8_t kSpeedAcross{2u};
  static_assert(kSpeedAcross > 0u, "a ball that reaches the paddles");
  // The most quarters it flies a step along x or z, either way.
  static constexpr uint8_t kMostSideways{3u};
  static_assert(kMostSideways < 4u,
                "a ball less than a voxel a step sideways, so that it passes "
                "no voxel by");
  // The paddles' side, in voxels.
  static constexpr uint8_t kPaddleSide{3u};
  static_assert((kPaddleSide > 0u) && (kPaddleSide < kLedsPerSide),
                "a paddle with room to move");
  /*
   * The quarters before the voxel beside a paddle from which it follows a
   * ball that flies toward it, a voxel a step: it reacts late, so that it
   * misses a ball now and then.
   */
  static constexpr uint8_t kFollowsWithin{6u};
  // The balls missed until it is done.
  static constexpr uint8_t kMisses{3u};
  static_assert(kMisses > 0u, "a game that ends");
  // The flashes of a face whose paddle missed, and the steps it is lit and
  // dark at each.
  static constexpr uint8_t kFlashes{2u};
  static constexpr uint8_t kStepsPerFlashHalf{3u};
  static_assert((kFlashes > 0u) && (kStepsPerFlashHalf > 0u),
                "a miss that flashes, and after it a ball served anew");
  static_assert((2u * kFlashes * kStepsPerFlashHalf) <= UINT8_MAX,
                "the steps of the flashes counted in a byte");
};

// A paddle on the left or the right face: its corner nearest x 0 and z 0.
struct Paddle {
  uint8_t x;
  uint8_t z;
};

// A voxel's place on a face of the paddles, along x and z.
struct FacePlace {
  uint8_t x;
  uint8_t z;
};

// Whether `paddle` covers the voxel at `place` of its face.
bool Covers(Paddle paddle, FacePlace place);

// `paddle` a voxel nearer, along x and along z, to where it is centred on
// the ball at `ball`, as far as the face lets it.
Paddle Follow(Paddle paddle, FacePlace ball);

// A speed along x or z of chance, from the most either way to it.
int8_t SidewaysOfChance();

}  // namespace internal
/*! \endcond */

/*!
 * \brief Pong: a ball that flies between two paddles on the left and the right
 *        face, which follow it by themselves, until three balls are missed.
 *
 * The ball is a voxel, served from the middle toward a face of chance; it
 * flies half a voxel each 40 ms toward a paddle and up to three quarters
 * sideways, by chance, and bounces off the other faces. A paddle, 3 x 3
 * voxels, moves a voxel nearer the ball each 40 ms once the ball comes within
 * a voxel and a half of the voxel beside it. A paddle that meets the ball
 * sends it back, at sideways speeds of chance anew; one that does not lets
 * its face flash twice, and the ball is served anew. After the third miss it
 * is done, mostly after 8 to 53 s, by chance: a game may last longer, and a
 * Playlist entry's seconds bound it. It draws its chance from the generator
 * that SeedEffects() seeds. An animation for a Player. 16 bytes of RAM.
 */
class Pong {
 public:
  /*!
   * \brief Makes the effect, which steps each `milliseconds_per_step`.
   *
   * \param[in] milliseconds_per_step The time of a step, its own 40 ms where
   *                                  left out; 0 for a step at each
   *                                  Player::Update() but the first.
   */
  explicit Pong(uint16_t milliseconds_per_step =
                    internal::PongSettings::kMillisecondsPerStep);

  /*!
   * \brief Moves the ball and the paddles on, or flashes the face of a miss; at
   *        the first step, serves the first ball, so that an effect that holds
   *        it is made when compiling (M-5).
   */
  void Step();

  /*!
   * \brief Draws the paddles and the ball, or the face that flashes, on
   *        `frame`, which it darkens first.
   *
   * \param[in,out] frame The frame to draw on.
   */
  void Draw(Frame& frame) const;

  /*!
   * \brief Returns whether the third ball is missed and its face has flashed.
   */
  bool IsDone() const;

  /*! \brief Returns the time of a step, as it was made with. */
  uint16_t GetMillisecondsPerStep() const { return milliseconds_per_step_; }

 private:
  void Begin();
  void Flash();
  void MovePaddles();
  void Serve();
  void FlyAcross();
  internal::FacePlace BallOnFace() const;

  internal::Motion x_{};
  internal::Motion y_{};
  internal::Motion z_{};
  internal::Paddle left_{0u, 0u};
  internal::Paddle right_{0u, 0u};
  uint8_t misses_{0u};
  // The steps of the flashes still to come, and whether they are the right
  // face's.
  uint8_t flash_{0u};
  bool flash_right_{false};
  // Whether the first step has served the first ball.
  bool started_{false};
  uint16_t milliseconds_per_step_;
};

}  // namespace ledcube

#endif  // LEDCUBE_SRC_LEDCUBE_EFFECT_PONG_H_
