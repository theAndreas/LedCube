// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

/*!
 * \file
 * \brief EightQueens, the search for places where no queen threatens another.
 */

#ifndef LEDCUBE_SRC_LEDCUBE_EFFECT_EIGHTQUEENS_H_
#define LEDCUBE_SRC_LEDCUBE_EFFECT_EIGHTQUEENS_H_

#include <Utl.h>
#include <stdint.h>
#include <utl/array.h>

#include "ledcube/Frame.h"

namespace ledcube {

/*! \cond */
namespace internal {

/*
 * The configuration of EightQueens: a value is changed here, and the class's
 * block and docs/effects.md with it. A static_assert checks the bound of each
 * value that has one, beside it, or in the source file where the bound needs
 * the constants of that file.
 */
struct EightQueensSettings {
  static constexpr uint16_t kMillisecondsPerStep{40u};
  // The steps the queens stand still once a solution is found.
  static constexpr uint8_t kShowSteps{50u};
  static_assert(kShowSteps > 0u, "a solution that is shown");
};

}  // namespace internal
/*! \endcond */

/*!
 * \brief Eight queens: the search for a place for each of eight chess queens,
 *        so that none threatens another.
 *
 * Row by row, a queen moves from field to field until it finds one no other
 * queen threatens, and where there is none, the queen of the row before moves
 * on. The floor shows the threatened fields; a queen in its place is 4 voxels
 * high, the one that searches 2. Where all have found theirs, they grow to the
 * height of the cube for 2 s; then the search goes on for the next of the 92
 * solutions. The first takes 35 s, a step each 40 ms. An animation for a
 * Player. 12 bytes of RAM. In flash no table.
 */
class EightQueens {
 public:
  /*!
   * \brief Makes the effect, which steps each `milliseconds_per_step`.
   *
   * \param[in] milliseconds_per_step The time of a step, its own 40 ms where
   *                                  left out; 0 for a step at each
   *                                  Player::Update() but the first.
   */
  explicit EightQueens(uint16_t milliseconds_per_step =
                           internal::EightQueensSettings::kMillisecondsPerStep);

  /*! \brief Moves a queen on, or lets the solution stand. */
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
  // Whether the queen of row `row_` is threatened by one of a row before.
  bool IsThreatened() const;
  // Moves the queen of row `row_` on, or the one of a row before where it is at
  // the end of its row.
  void MoveOn();

  // The column of the queen of each row up to `row_`, the one that searches.
  utl::array<uint8_t, kLedsPerSide> columns_{};
  uint8_t row_{0u};
  // The steps a solution has been shown.
  uint8_t shown_{0u};
  uint16_t milliseconds_per_step_;
};

}  // namespace ledcube

#endif  // LEDCUBE_SRC_LEDCUBE_EFFECT_EIGHTQUEENS_H_
