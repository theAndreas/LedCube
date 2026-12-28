// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

/*!
 * \file
 * \brief Snakes, three snakes that keep out of each other's way.
 */

#ifndef LEDCUBE_SRC_LEDCUBE_EFFECT_SNAKES_H_
#define LEDCUBE_SRC_LEDCUBE_EFFECT_SNAKES_H_

#include <Utl.h>
#include <stdint.h>
#include <utl/array.h>

#include "ledcube/Frame.h"
#include "ledcube/effect/Snake.h"

namespace ledcube {

/*! \cond */
namespace internal {

/*
 * The configuration of Snakes: a value is changed here, and the class's block
 * and docs/effects.md with it. A static_assert checks the bound of each value
 * that has one, beside it, or in the source file where the bound needs the
 * constants of that file.
 */
struct SnakesSettings {
  static constexpr uint16_t kMillisecondsPerStep{80u};
  // A snake takes a way of chance, which may be the one it goes, at one step in
  // so many.
  static constexpr uint32_t kTurnsOneIn{4u};
  static_assert((kTurnsOneIn > 0u) && (kTurnsOneIn <= (UINT8_MAX + 1u)),
                "a step to turn at, within what DrawnBelow() draws");
};

constexpr uint8_t kSnakes{3u};

// A snake, and the way its head goes, as NextOn() numbers them.
struct CrawlingSnake {
  SnakeBody body;
  uint8_t way;
};

using SnakePack = utl::array<CrawlingSnake, kSnakes>;

// The snakes as they start, each in a corner of its own.
SnakePack SnakesInTheirCorners();

/*
 * Moves the snake `index` of `snakes` a voxel on, by a way of chance where it
 * turns or cannot go on. Where no way is free of all the snakes its head stays,
 * so that its body draws in.
 */
void Crawl(SnakePack& snakes, uint8_t index);

}  // namespace internal
/*! \endcond */

/*!
 * \brief Three snakes of eight voxels that wander through the cube and keep out
 *        of each other's way.
 *
 * Each comes out of a corner of its own and moves as Snake does, a voxel a step
 * of 80 ms: at one step in four it takes a way of chance, which may be the one
 * it goes, and it turns where a wall, another snake or its own body lies ahead,
 * so that no two ever cross. One that is shut in waits while its body draws in,
 * until a way is free. Its chance is from the generator that SeedEffects()
 * seeds. An animation for a Player. 77 bytes of RAM, and 64 of the stack while
 * it steps.
 */
class Snakes {
 public:
  /*!
   * \brief Makes the effect, which steps each `milliseconds_per_step`.
   *
   * \param[in] milliseconds_per_step The time of a step, its own 80 ms where
   *                                  left out; 0 for a step at each
   *                                  Player::Update() but the first.
   */
  explicit Snakes(uint16_t milliseconds_per_step =
                      internal::SnakesSettings::kMillisecondsPerStep);

  /*!
   * \brief Moves each snake a voxel on, one after the other.
   */
  void Step();

  /*!
   * \brief Draws the snakes on `frame`, which it darkens first.
   *
   * \param[in,out] frame The frame to draw on.
   */
  void Draw(Frame& frame) const;

  /*! \brief Returns false: it runs on and on. */
  static constexpr bool IsDone() { return false; }

  /*! \brief Returns the time of a step, as it was made with. */
  uint16_t GetMillisecondsPerStep() const { return milliseconds_per_step_; }

 private:
  internal::SnakePack snakes_{internal::SnakesInTheirCorners()};
  uint16_t milliseconds_per_step_;
};

}  // namespace ledcube

#endif  // LEDCUBE_SRC_LEDCUBE_EFFECT_SNAKES_H_
