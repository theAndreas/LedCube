// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

/*!
 * \file
 * \brief ChristmasTree, a Christmas tree that turns, with blinking lights and a
 *        star.
 */

#ifndef LEDCUBE_SRC_LEDCUBE_EFFECT_CHRISTMASTREE_H_
#define LEDCUBE_SRC_LEDCUBE_EFFECT_CHRISTMASTREE_H_

#include <stdint.h>

#include "ledcube/Frame.h"

namespace ledcube {

/*! \cond */
namespace internal {

/*
 * The configuration of ChristmasTree: a value is changed here, and the class's
 * block and docs/effects.md with it. A static_assert checks the bound of each
 * value that has one, beside it, or in the source file where the bound needs
 * the constants of that file.
 */
struct ChristmasTreeSettings {
  static constexpr uint16_t kMillisecondsPerStep{150u};
  // The angle it turns on a step, in 256ths of a turn.
  static constexpr uint8_t kAnglePerStep{4u};
};

}  // namespace internal
/*! \endcond */

/*!
 * \brief A Christmas tree that turns about the central axis, its lights
 *        blinking and a star at its top.
 *
 * A trunk of 2 x 2 voxels, six layers of eight lights each on circles that
 * narrow upward, of which every fourth is dark by turns, and a star of 2 x 2
 * voxels that goes out at one step in four. It turns once each 9.6 s. An
 * animation for a Player. 3 bytes of RAM. In flash Sine() with its table of 65
 * bytes, unless the sketch has it.
 */
class ChristmasTree {
 public:
  /*!
   * \brief Makes the effect, which steps each `milliseconds_per_step`.
   *
   * \param[in] milliseconds_per_step The time of a step, its own 150 ms where
   *                                  left out; 0 for a step at each
   *                                  Player::Update() but the first.
   */
  explicit ChristmasTree(
      uint16_t milliseconds_per_step =
          internal::ChristmasTreeSettings::kMillisecondsPerStep);

  /*!
   * \brief Turns the tree on, and changes which lights are dark.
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
  // The steps gone by, of which 64 are a turn.
  uint8_t step_{0u};
  uint16_t milliseconds_per_step_;
};

}  // namespace ledcube

#endif  // LEDCUBE_SRC_LEDCUBE_EFFECT_CHRISTMASTREE_H_
