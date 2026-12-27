// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

/*!
 * \file
 * \brief Snake, a snake that wanders through the cube by itself.
 */

#ifndef LEDCUBE_SRC_LEDCUBE_EFFECT_SNAKE_H_
#define LEDCUBE_SRC_LEDCUBE_EFFECT_SNAKE_H_

#include <Utl.h>
#include <stdint.h>
#include <utl/array.h>

#include "ledcube/Frame.h"

namespace ledcube {

/*! \cond */
namespace internal {

/*
 * The configuration of Snake: a value is changed here, and the class's block
 * and docs/effects.md with it. A static_assert checks the bound of each value
 * that has one, beside it, or in the source file where the bound needs the
 * constants of that file.
 */
struct SnakeSettings {
  static constexpr uint16_t kMillisecondsPerStep{80u};
  static constexpr uint8_t kLength{8u};
  static_assert(kLength > 1u, "a head and a tail at least");
  // It takes a way of chance, which may be the one it goes, at one step in so
  // many.
  static constexpr uint32_t kTurnsOneIn{4u};
  static_assert(kTurnsOneIn > 0u, "a step to turn at");
};

// The voxels of a snake, its head first and its tail last.
using SnakeBody = utl::array<Voxel, SnakeSettings::kLength>;

// The ways are those of NextOn() of way.h.

// Whether the head of `body` can go to `voxel`: it lies within the cube, and
// the snake not on it, but for the tail, which moves away meanwhile.
bool IsFree(SnakeBody const& body, Voxel voxel);

// The first way the head of `body` can go, tried from `way` on, or `way` where
// it can go none, as the snake has curled up around its head.
uint8_t FreeWayFrom(uint8_t way, SnakeBody const& body);

// `body` a step later: its head at `head`, and each voxel behind where the one
// before it was, so that it draws in where the head stays.
SnakeBody MovedTo(Voxel head, SnakeBody const& body);

/*
 * `body` a step later: its head a voxel on `way`, and each voxel behind where
 * the one before it was. Where the way is not free the head stays, so that the
 * body draws in and its tail frees a way.
 */
SnakeBody MovedOn(uint8_t way, SnakeBody const& body);

// Lights the voxels of `body` on `frame`.
void DrawSnake(Frame& frame, SnakeBody const& body);

}  // namespace internal
/*! \endcond */

/*!
 * \brief A snake of eight voxels that wanders through the cube by itself.
 *
 * It comes out of the corner at 0, 0, 0 and moves a voxel a step. At one step
 * in four it takes a way of chance, which may be the one it goes, and it turns
 * where a wall or its own body lies ahead, so that it never runs through
 * itself. Where it has curled up around its head, the head waits while the body
 * draws in, until a way is free. Its chance is from the generator that
 * SeedEffects() seeds. An animation for a Player. 27 bytes of RAM.
 */
class Snake {
 public:
  /*!
   * \brief Makes the effect, which steps each `milliseconds_per_step`.
   *
   * \param[in] milliseconds_per_step The time of a step, its own 80 ms where
   *                                  left out; 0 for a step at each
   *                                  Player::Update() but the first.
   */
  explicit Snake(uint16_t milliseconds_per_step =
                     internal::SnakeSettings::kMillisecondsPerStep);

  /*!
   * \brief Moves the snake a voxel on, and turns it where it has to or chance
   *        says.
   */
  void Step();

  /*!
   * \brief Draws the snake on `frame`, which it darkens first.
   *
   * \param[in,out] frame The frame to draw on.
   */
  void Draw(Frame& frame) const;

  /*! \brief Returns false: it runs on and on. */
  static constexpr bool IsDone() { return false; }

  /*! \brief Returns the time of a step, as it was made with. */
  uint16_t GetMillisecondsPerStep() const { return milliseconds_per_step_; }

 private:
  // All in the corner at 0, 0, 0 at first.
  internal::SnakeBody body_{};
  // The way the head goes, as NextOn() numbers them.
  uint8_t way_{0u};
  uint16_t milliseconds_per_step_;
};

}  // namespace ledcube

#endif  // LEDCUBE_SRC_LEDCUBE_EFFECT_SNAKE_H_
