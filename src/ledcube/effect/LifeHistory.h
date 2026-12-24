// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

/*!
 * \file
 * \brief LifeHistory, the Game of Life in the bottom layer, its past rising
 *        through the cube.
 */

#ifndef LEDCUBE_SRC_LEDCUBE_EFFECT_LIFEHISTORY_H_
#define LEDCUBE_SRC_LEDCUBE_EFFECT_LIFEHISTORY_H_

#include <Utl.h>
#include <stdint.h>
#include <utl/array.h>

#include "ledcube/Frame.h"

namespace ledcube {

/*! \cond */
namespace internal {

// A generation of the automaton, 8 x 8 cells: row y, the cell at x as bit x.
using Generation = utl::array<uint8_t, kLedsPerSide>;

// The living cells of the eight about the cell at `x` and `y`, the rows and
// the columns wrapping around, as on a torus.
uint8_t NeighboursOf(Generation const& generation, uint8_t x, uint8_t y);

// The generation after `generation`, by the rule of LifeHistorySettings.
Generation Next(Generation const& generation);

/*
 * A generation of chance, each cell living with a chance of 1 in
 * LifeHistorySettings::kAliveOneIn; its chance from the generator
 * SeedEffects() seeds.
 */
Generation GenerationOfChance();

/*
 * The generation that follows `now`, after `before`: the next, or one of
 * chance where the next stands still, the same as `now` or as `before`, as
 * one that has died out does.
 */
Generation Following(Generation const& now, Generation const& before);

/*
 * The configuration of LifeHistory: a value is changed here, and the class's
 * block and docs/effects.md with it. A static_assert checks the bound of each
 * value that has one, beside it, or in the source file where the bound needs
 * the constants of that file.
 */
struct LifeHistorySettings {
  static constexpr uint16_t kMillisecondsPerStep{150u};
  /*
   * The rule, Conway's B3/S23, as the counts of living neighbours, count n as
   * bit n: a dead cell is born with 3, a living one lives on with 2 or 3.
   */
  static constexpr uint16_t kBornWith{0x0008u};
  static constexpr uint16_t kLivesOnWith{0x000Cu};
  // A cell of a generation of chance lives with a chance of 1 in 3.
  static constexpr uint32_t kAliveOneIn{3u};
  static_assert(kAliveOneIn > 1u,
                "a generation of chance in which not every cell lives");
};

}  // namespace internal
/*! \endcond */

/*!
 * \brief The Game of Life: a generation each step in the bottom layer, its past
 *        rising a layer a step, so that the height shows the time, on and on.
 *
 * Conway's rule on 8 x 8 cells whose edges wrap around, as on a torus: a dead
 * cell with 3 living neighbours is born, a living one with 2 or 3 lives on,
 * any other dies. A generation each 150 ms in the bottom layer; the seven
 * before it above it, the oldest at the top. It starts with a generation of
 * chance, each cell living with a chance of 1 in 3, and starts anew so where
 * life stands still: where the next generation would be the same as the one
 * now or the one before, as one that has died out is. It draws its chance
 * from the generator that SeedEffects() seeds. An animation for a Player. 67
 * bytes of RAM.
 */
class LifeHistory {
 public:
  /*!
   * \brief Makes the effect, which steps each `milliseconds_per_step`.
   *
   * \param[in] milliseconds_per_step The time of a step, its own 150 ms where
   *                                  left out; 0 for a step at each
   *                                  Player::Update() but the first.
   */
  explicit LifeHistory(uint16_t milliseconds_per_step =
                           internal::LifeHistorySettings::kMillisecondsPerStep);

  /*!
   * \brief Lays the next generation in the bottom layer and lets the others
   *        rise a layer; at the first step, lays one of chance, so that an
   *        effect that holds it is made when compiling (M-5).
   */
  void Step();

  /*!
   * \brief Draws the generations on `frame`, each in its layer, and darkens the
   *        rest.
   *
   * \param[in,out] frame The frame to draw on.
   */
  void Draw(Frame& frame) const;

  /*! \brief Returns false: life goes on and on. */
  static constexpr bool IsDone() { return false; }

  /*! \brief Returns the time of a step, as it was made with. */
  uint16_t GetMillisecondsPerStep() const { return milliseconds_per_step_; }

 private:
  // The generation of each layer, the newest in layer 0.
  utl::array<internal::Generation, kLedsPerSide> layers_{};
  // Whether the first step has laid a generation.
  bool started_{false};
  uint16_t milliseconds_per_step_;
};

}  // namespace ledcube

#endif  // LEDCUBE_SRC_LEDCUBE_EFFECT_LIFEHISTORY_H_
