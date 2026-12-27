// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

/*!
 * \file
 * \brief Pipes, pipes that grow through the cube until it is full.
 */

#ifndef LEDCUBE_SRC_LEDCUBE_EFFECT_PIPES_H_
#define LEDCUBE_SRC_LEDCUBE_EFFECT_PIPES_H_

#include <Utl.h>
#include <stdint.h>

#include "ledcube/Frame.h"
#include "ledcube/effect/way.h"

namespace ledcube {

/*! \cond */
namespace internal {

/*
 * The configuration of Pipes: a value is changed here, and the class's block
 * and docs/effects.md with it. A static_assert checks the bound of each value
 * that has one, beside it, or in the source file where the bound needs the
 * constants of that file.
 */
struct PipesSettings {
  static constexpr uint16_t kMillisecondsPerStep{50u};
  // A pipe takes a way of chance, which may be the one it goes, at one step in
  // so many.
  static constexpr uint32_t kBendsOneIn{4u};
  static_assert(kBendsOneIn > 0u, "a step to bend at");
  // The steps it rests before it is done.
  static constexpr uint8_t kRestSteps{20u};
  static_assert(kRestSteps > 0u, "a rest, which the steps are counted of");
};

// Whether a pipe of `pipes` can grow to `voxel` from the one beside it: it lies
// within the cube, is dark, and has no other part of a pipe beside it.
bool CanGrowTo(Frame const& pipes, Voxel voxel);

/*
 * The way, of NextOn(), a pipe of `pipes` grows from its end at `end`: `way`
 * on, or one of chance where it bends or cannot go on, or kWays where it can
 * grow none.
 */
uint8_t WayOn(uint8_t way, Frame const& pipes, Voxel end);

// A dark voxel of chance with no pipe beside it, for another to start at; one
// beyond the cube where none is left.
Voxel PlaceForAPipe(Frame const& pipes);

}  // namespace internal
/*! \endcond */

/*!
 * \brief Pipes that grow through the cube one after another, with bends, until
 *        no room is left.
 *
 * A pipe starts at a place of chance and grows a voxel a step of 50 ms. At one
 * step in four it takes a way of chance, which may be the one it goes, and it
 * bends where a wall or a pipe lies ahead. It keeps a voxel away from every
 * other pipe and from itself, so that each can be followed; where it can grow
 * no more, another starts. Once there is no place left for one, the cube rests
 * for a second and the effect is done, after 11 to 15 s, as chance has it. Its
 * chance is from the generator that SeedEffects() seeds. An animation for a
 * Player. 71 bytes of RAM.
 */
class Pipes {
 public:
  /*!
   * \brief Makes the effect, which steps each `milliseconds_per_step`.
   *
   * \param[in] milliseconds_per_step The time of a step, its own 50 ms where
   *                                  left out; 0 for a step at each
   *                                  Player::Update() but the first.
   */
  explicit Pipes(uint16_t milliseconds_per_step =
                     internal::PipesSettings::kMillisecondsPerStep);

  /*!
   * \brief Grows the pipe by a voxel, or starts another where it cannot grow.
   *        Once done, changes nothing.
   */
  void Step();

  /*!
   * \brief Draws the pipes on `frame`, which it darkens first.
   *
   * \param[in,out] frame The frame to draw on.
   */
  void Draw(Frame& frame) const;

  /*! \brief Returns whether the cube is full and has rested. */
  bool IsDone() const { return rested_ == internal::PipesSettings::kRestSteps; }

  /*! \brief Returns the time of a step, as it was made with. */
  uint16_t GetMillisecondsPerStep() const { return milliseconds_per_step_; }

 private:
  // Lights `voxel` as the end of the pipe that grows.
  void GrowTo(Voxel voxel);

  Frame pipes_{};
  // The end of the pipe that grows.
  Voxel end_{0u, 0u, 0u};
  // The way it grows, as NextOn() numbers them, or kWays where none does.
  uint8_t way_{internal::kWays};
  // The steps since the cube was full.
  uint8_t rested_{0u};
  uint16_t milliseconds_per_step_;
};

}  // namespace ledcube

#endif  // LEDCUBE_SRC_LEDCUBE_EFFECT_PIPES_H_
