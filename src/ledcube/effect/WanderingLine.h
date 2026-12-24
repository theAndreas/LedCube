// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

/*!
 * \file
 * \brief WanderingLine, a line that runs around the side faces, its height
 *        wandering by chance.
 */

#ifndef LEDCUBE_SRC_LEDCUBE_EFFECT_WANDERINGLINE_H_
#define LEDCUBE_SRC_LEDCUBE_EFFECT_WANDERINGLINE_H_

#include <Utl.h>
#include <stdint.h>
#include <utl/array.h>

#include "ledcube/Frame.h"

namespace ledcube {

/*! \cond */
namespace internal {

/*
 * The configuration of WanderingLine: a value is changed here, and the class's
 * block and docs/effects.md with it. A static_assert checks the bound of each
 * value that has one, beside it, or in the source file where the bound needs
 * the constants of that file.
 */
struct WanderingLineSettings {
  static constexpr uint16_t kMillisecondsPerStep{40u};
  // The columns of the line, less than the 28 round the cube.
  static constexpr uint8_t kLength{20u};
};

}  // namespace internal
/*! \endcond */

/*!
 * \brief A line of 20 voxels that runs around the cube's four side faces, its
 *        height wandering up and down by chance.
 *
 * Each step its head moves a column on along the way CirclingText runs, a voxel
 * higher or lower than before or as high, and its tail follows. It starts dark
 * and goes round once each 1.12 s. An animation for a Player. 24 bytes of RAM.
 */
class WanderingLine {
 public:
  /*!
   * \brief Makes the effect, which steps each `milliseconds_per_step`.
   *
   * \param[in] milliseconds_per_step The time of a step, its own 40 ms where
   *                                  left out; 0 for a step at each
   *                                  Player::Update() but the first.
   */
  explicit WanderingLine(
      uint16_t milliseconds_per_step =
          internal::WanderingLineSettings::kMillisecondsPerStep);

  /*!
   * \brief Moves the head on by a column, at a height by chance beside the
   *        last.
   */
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
  // The heights of the line from its head to its tail, of which the first
  // length_ are lit.
  utl::array<uint8_t, internal::WanderingLineSettings::kLength> heights_{};
  uint8_t length_{0u};
  // The column of the ring its head lies at, 0 to 27.
  uint8_t head_{0u};
  uint16_t milliseconds_per_step_;
};

}  // namespace ledcube

#endif  // LEDCUBE_SRC_LEDCUBE_EFFECT_WANDERINGLINE_H_
