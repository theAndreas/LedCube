// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

/*!
 * \file
 * \brief LifeInSpace, the Game of Life in three dimensions.
 */

#ifndef LEDCUBE_SRC_LEDCUBE_EFFECT_LIFEINSPACE_H_
#define LEDCUBE_SRC_LEDCUBE_EFFECT_LIFEINSPACE_H_

#include <Utl.h>
#include <stdint.h>
#include <utl/array.h>

#include "ledcube/Frame.h"

namespace ledcube {

/*! \cond */
namespace internal {

/*
 * The configuration of LifeInSpace: a value is changed here, and the class's
 * block and docs/effects.md with it. A static_assert checks the bound of each
 * value that has one, beside it, or in the source file where the bound needs
 * the constants of that file.
 */
struct LifeInSpaceSettings {
  static constexpr uint16_t kMillisecondsPerStep{200u};
  // The rule, 4555 as Carter Bays numbers it: a living cell lives on with 4 to
  // 5 living neighbours, a dead one is born with 5 to 5.
  static constexpr uint8_t kLivesOnFrom{4u};
  static constexpr uint8_t kLivesOnTo{5u};
  static constexpr uint8_t kBornFrom{5u};
  static constexpr uint8_t kBornTo{5u};
  static_assert(kBornFrom > 0u, "a cube that has died out stays dark");
  // The generations from one of chance to the next at most, as a life may end
  // in cells that come and go for ever.
  static constexpr uint8_t kMostGenerations{60u};
  static_assert(kMostGenerations > 1u, "a generation that follows");
};

// A count for each cell of a row along x.
using RowCounts = utl::array<uint8_t, kLedsPerSide>;

/*
 * A row along x of a generation of chance, each cell living with a chance of 3
 * in 16: eight cells of a draw, rather than one, as 512 draws below a bound
 * take 30 ms on the AVR.
 */
uint8_t RowOfChance();

/*
 * The living cells of the 26 about each cell of the row along x at `start`, the
 * cube wrapping around at its faces. A row at a time, as a cell shares the most
 * of its neighbours with the next.
 */
RowCounts NeighboursOfRow(Frame const& generation, Voxel start);

// The generation after `generation`, by the rule of LifeInSpaceSettings.
Frame NextInSpace(Frame const& generation);

// Whether every cell of `a` is as in `b`.
bool IsSame(Frame const& a, Frame const& b);

}  // namespace internal
/*! \endcond */

/*!
 * \brief The Game of Life in three dimensions, a generation a step, on and on.
 *
 * The rule is 4555 of Carter Bays: a living cell lives on with 4 or 5 living
 * neighbours of its 26, a dead one is born with 5, any other is dead. The cube
 * wraps around at its faces. A generation each 200 ms. It starts with one of
 * chance, each cell living with a chance of 3 in 16, and starts anew so where
 * life has died out or stands still, and after 60 generations at the latest,
 * as life may end in a few cells that come and go for ever. Its chance is from
 * the generator that SeedEffects() seeds. An animation for a Player. A
 * step takes some 24 ms on the AVR at 16 MHz, 28 ms where it starts anew. 67
 * bytes of RAM, and 64 of the stack while it steps.
 */
class LifeInSpace {
 public:
  /*!
   * \brief Makes the effect, which steps each `milliseconds_per_step`.
   *
   * \param[in] milliseconds_per_step The time of a step, its own 200 ms where
   *                                  left out; 0 for a step at each
   *                                  Player::Update() but the first.
   */
  explicit LifeInSpace(uint16_t milliseconds_per_step =
                           internal::LifeInSpaceSettings::kMillisecondsPerStep);

  /*!
   * \brief Goes on to the next generation, or to one of chance where life has
   *        come to its end, as at the first step.
   */
  void Step();

  /*!
   * \brief Draws the living cells on `frame`, and darkens the rest.
   *
   * \param[in,out] frame The frame to draw on.
   */
  void Draw(Frame& frame) const;

  /*! \brief Returns false: life goes on and on. */
  static constexpr bool IsDone() { return false; }

  /*! \brief Returns the time of a step, as it was made with. */
  uint16_t GetMillisecondsPerStep() const { return milliseconds_per_step_; }

 private:
  // Dark before the first step: a cube that has died out, for which a
  // generation of chance follows.
  Frame cells_{};
  // The generations since the last one of chance, itself among them.
  uint8_t age_{0u};
  uint16_t milliseconds_per_step_;
};

}  // namespace ledcube

#endif  // LEDCUBE_SRC_LEDCUBE_EFFECT_LIFEINSPACE_H_
