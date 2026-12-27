// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

/*!
 * \file
 * \brief SortedColumns, columns of chance that sort themselves by their height.
 */

#ifndef LEDCUBE_SRC_LEDCUBE_EFFECT_SORTEDCOLUMNS_H_
#define LEDCUBE_SRC_LEDCUBE_EFFECT_SORTEDCOLUMNS_H_

#include <Utl.h>
#include <stdint.h>
#include <utl/array.h>
#include <utl/limits.h>

#include "ledcube/Frame.h"

namespace ledcube {

/*! \cond */
namespace internal {

/*
 * The configuration of SortedColumns: a value is changed here, and the class's
 * block and docs/effects.md with it. A static_assert checks the bound of each
 * value that has one, beside it, or in the source file where the bound needs
 * the constants of that file.
 */
struct SortedColumnsSettings {
  static constexpr uint16_t kMillisecondsPerStep{60u};
  // The steps the columns stand still before they sort and after.
  static constexpr uint8_t kHold{10u};
};

constexpr uint8_t kColumns{kLedsPerSide * kLedsPerSide};

/*
 * The steps until the columns are sorted and have stood still. They sort in as
 * many passes as there are columns, which an odd-even transposition sort needs
 * at most.
 */
constexpr uint16_t kSortedColumnsSteps{SortedColumnsSettings::kHold + kColumns +
                                       SortedColumnsSettings::kHold};
static_assert(kSortedColumnsSteps <= utl::numeric_limits<uint8_t>::Max(),
              "a count of steps that a byte holds");

}  // namespace internal
/*! \endcond */

/*!
 * \brief The 64 columns, filled up to heights of chance, that sort themselves
 *        until they stand as a staircase.
 *
 * Eight columns of each height, 1 to 8, in an order of chance from the
 * generator that SeedEffects() seeds. They stand in a line that runs to and fro
 * through the cube, and in each step neighbors in it that stand the wrong way
 * round change places. After 64 steps each row is a stair, the lowest on the
 * left as seen from the front. The columns stand still for 10 steps before and
 * after; it is done after 5.04 s. An animation for a Player. 67 bytes of RAM, 1
 * a column.
 */
class SortedColumns {
 public:
  /*!
   * \brief Makes the effect, which steps each `milliseconds_per_step`.
   *
   * \param[in] milliseconds_per_step The time of a step, its own 60 ms where
   *                                  left out; 0 for a step at each
   *                                  Player::Update() but the first.
   */
  explicit SortedColumns(
      uint16_t milliseconds_per_step =
          internal::SortedColumnsSettings::kMillisecondsPerStep);

  /*!
   * \brief Lets the neighbors that stand the wrong way round change places; at
   *        the first step, gives the columns their heights. Nothing once done.
   */
  void Step();

  /*!
   * \brief Draws the effect on `frame`, whose voxels it writes all; dark before
   *        the first step.
   *
   * \param[in,out] frame The frame to draw on.
   */
  void Draw(Frame& frame) const;

  /*! \brief Returns whether the columns are sorted and have stood still. */
  bool IsDone() const { return steps_ == internal::kSortedColumnsSteps; }

  /*! \brief Returns the time of a step, as it was made with. */
  uint16_t GetMillisecondsPerStep() const { return milliseconds_per_step_; }

 private:
  void Shuffle();
  void SortFrom(uint8_t first);

  // By the place along the line that runs to and fro through the cube: 1 to 8,
  // and 0 before the first step.
  utl::array<uint8_t, internal::kColumns> heights_{};
  uint8_t steps_{0u};
  uint16_t milliseconds_per_step_;
};

}  // namespace ledcube

#endif  // LEDCUBE_SRC_LEDCUBE_EFFECT_SORTEDCOLUMNS_H_
