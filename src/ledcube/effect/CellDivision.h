// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

/*!
 * \file
 * \brief CellDivision, a cell that divides into two, four and eight.
 */

#ifndef LEDCUBE_SRC_LEDCUBE_EFFECT_CELLDIVISION_H_
#define LEDCUBE_SRC_LEDCUBE_EFFECT_CELLDIVISION_H_

#include <stdint.h>

#include "ledcube/Frame.h"

namespace ledcube {

/*! \cond */
namespace internal {

/*
 * The configuration of CellDivision: a value is changed here, and the class's
 * block and docs/effects.md with it. A static_assert checks the bound of each
 * value that has one, beside it, or in the source file where the bound needs
 * the constants of that file.
 */
struct CellDivisionSettings {
  static constexpr uint16_t kMillisecondsPerStep{60u};
  // The steps in which the first cell grows.
  static constexpr uint8_t kGrowSteps{12u};
  // The steps it stays one, those of each division, and those the two and the
  // four cells stay before the next.
  static constexpr uint8_t kWholeSteps{16u};
  static constexpr uint8_t kDivideSteps{20u};
  static constexpr uint8_t kRestSteps{12u};
  // The steps the eight cells stay, those in which they drift out of the cube,
  // and those it is dark then.
  static constexpr uint8_t kEightSteps{24u};
  static constexpr uint8_t kDriftSteps{14u};
  static constexpr uint8_t kDarkSteps{8u};
  static_assert((kGrowSteps > 0u) && (kDivideSteps > 0u) && (kDriftSteps > 0u),
                "cells that take time");
};

}  // namespace internal
/*! \endcond */

/*!
 * \brief A cell that divides: into two along x, four along y and eight along z,
 *        which drift apart.
 *
 * It grows from nothing within 0.7 s, a membrane about a nucleus. Its nucleus
 * parts first at a division, of 1.2 s each, and the cell is pinched in between.
 * The eight cells drift out of the cube through its corners, and the next one
 * grows, after 9.5 s in all. An animation for a Player, a step each 60 ms. 3
 * bytes of RAM and a byte of padding on a processor of 32 bits.
 */
class CellDivision {
 public:
  /*!
   * \brief Makes the effect, which steps each `milliseconds_per_step`.
   *
   * \param[in] milliseconds_per_step The time of a step, its own 60 ms where
   *                                  left out; 0 for a step at each
   *                                  Player::Update() but the first.
   */
  explicit CellDivision(
      uint16_t milliseconds_per_step =
          internal::CellDivisionSettings::kMillisecondsPerStep);

  /*! \brief Lets the cells grow, divide or drift on. */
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
  uint8_t step_{0u};
  uint16_t milliseconds_per_step_;
};

}  // namespace ledcube

#endif  // LEDCUBE_SRC_LEDCUBE_EFFECT_CELLDIVISION_H_
