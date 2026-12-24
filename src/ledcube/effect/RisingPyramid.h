// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

/*!
 * \file
 * \brief RisingPyramid, a stepped pyramid that pushes out of the bottom layer.
 */

#ifndef LEDCUBE_SRC_LEDCUBE_EFFECT_RISINGPYRAMID_H_
#define LEDCUBE_SRC_LEDCUBE_EFFECT_RISINGPYRAMID_H_

#include <stdint.h>

#include "ledcube/Frame.h"
#include "ledcube/effect/BackAndForth.h"

namespace ledcube {

/*! \cond */
namespace internal {

/*
 * The configuration of RisingPyramid: a value is changed here, and the class's
 * block and docs/effects.md with it. A static_assert checks the bound of each
 * value that has one, beside it, or in the source file where the bound needs
 * the constants of that file.
 */
struct RisingPyramidSettings {
  static constexpr uint16_t kMillisecondsPerStep{100u};
};

}  // namespace internal
/*! \endcond */

/*!
 * \brief A stepped pyramid that pushes up out of the bottom layer and sinks
 *        back into it.
 *
 * It starts as the bottom layer. Its steps are the square rings of columns,
 * each 2 voxels higher than the one outside it: 1, 3, 5 and 7 voxels at its
 * full height. It is done as the bottom layer again, after 12 steps, 1.2 s. An
 * animation for a Player. 6 bytes of RAM.
 */
class RisingPyramid {
 public:
  /*!
   * \brief Makes the effect, which steps each `milliseconds_per_step`.
   *
   * \param[in] milliseconds_per_step The time of a step, its own 100 ms where
   *                                  left out; 0 for a step at each
   *                                  Player::Update() but the first.
   */
  explicit RisingPyramid(
      uint16_t milliseconds_per_step =
          internal::RisingPyramidSettings::kMillisecondsPerStep);

  /*!
   * \brief Raises or sinks the pyramid by a layer.
   */
  void Step();

  /*!
   * \brief Draws the effect on `frame`, whose voxels it darkens first.
   *
   * \param[in,out] frame The frame to draw on.
   */
  void Draw(Frame& frame) const;

  /*! \brief Returns whether it has sunk back into the bottom layer. */
  bool IsDone() const { return done_; }

  /*! \brief Returns the time of a step, as it was made with. */
  uint16_t GetMillisecondsPerStep() const { return milliseconds_per_step_; }

 private:
  // The layers it stands out of the bottom one, 0 to 6.
  internal::BackAndForth position_{kLastCoordinate - 1u};
  bool done_{false};
  uint16_t milliseconds_per_step_;
};

}  // namespace ledcube

#endif  // LEDCUBE_SRC_LEDCUBE_EFFECT_RISINGPYRAMID_H_
