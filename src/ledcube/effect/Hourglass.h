// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

/*!
 * \file
 * \brief Hourglass, sand that trickles from the top half of the cube to the
 *        bottom.
 */

#ifndef LEDCUBE_SRC_LEDCUBE_EFFECT_HOURGLASS_H_
#define LEDCUBE_SRC_LEDCUBE_EFFECT_HOURGLASS_H_

#include <stdint.h>

#include "ledcube/Frame.h"

namespace ledcube {

/*! \cond */
namespace internal {

/*
 * The configuration of Hourglass: a value is changed here, and the class's
 * block and docs/effects.md with it. A static_assert checks the bound of each
 * value that has one, beside it, or in the source file where the bound needs
 * the constants of that file.
 */
struct HourglassSettings {
  static constexpr uint16_t kMillisecondsPerStep{50u};
  // The steps the sand rests once all has fallen, before it turns.
  static constexpr uint8_t kRestSteps{10u};
};

}  // namespace internal
/*! \endcond */

/*!
 * \brief Sand of 120 grains, a voxel each, that trickles from the top half of
 *        the cube through its middle to the bottom half, a grain a step.
 *
 * In the top half the sand fills squares about the central axis, of 8 x 8
 * voxels in layer 7 down to 2 x 2 in layer 4, the neck, and sinks from the
 * middle of its surface; in the bottom half it piles up from the middle of
 * the bottom layer into the same shape upside down, while a stream falls
 * through the middle. All has fallen after 120 steps; after 10 more the
 * hourglass turns over about the x axis, a quarter a step, and is done after
 * 132 steps, 6.6 s, with the sand at the top again, where the next run
 * starts. No chance. An animation for a Player. 3 bytes of RAM; a table of 5
 * bytes in flash.
 */
class Hourglass {
 public:
  /*!
   * \brief Makes the effect, which steps each `milliseconds_per_step`.
   *
   * \param[in] milliseconds_per_step The time of a step, its own 50 ms where
   *                                  left out; 0 for a step at each
   *                                  Player::Update() but the first.
   */
  explicit Hourglass(uint16_t milliseconds_per_step =
                         internal::HourglassSettings::kMillisecondsPerStep);

  /*!
   * \brief Lets a grain fall, the sand rest or the hourglass turn; once done,
   *        stays with the sand at the top.
   */
  void Step();

  /*!
   * \brief Draws the sand on `frame`, which it darkens first.
   *
   * \param[in,out] frame The frame to draw on.
   */
  void Draw(Frame& frame) const;

  /*! \brief Returns whether the sand has fallen and the hourglass turned. */
  bool IsDone() const;

  /*! \brief Returns the time of a step, as it was made with. */
  uint16_t GetMillisecondsPerStep() const { return milliseconds_per_step_; }

 private:
  // The steps made, 0 to 132.
  uint8_t steps_{0u};
  uint16_t milliseconds_per_step_;
};

}  // namespace ledcube

#endif  // LEDCUBE_SRC_LEDCUBE_EFFECT_HOURGLASS_H_
