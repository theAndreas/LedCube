// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

/*!
 * \file
 * \brief Spider, a spider on its thread.
 */

#ifndef LEDCUBE_SRC_LEDCUBE_EFFECT_SPIDER_H_
#define LEDCUBE_SRC_LEDCUBE_EFFECT_SPIDER_H_

#include <stdint.h>

#include "ledcube/Frame.h"

namespace ledcube {

/*! \cond */
namespace internal {

/*
 * The configuration of Spider: a value is changed here, and the class's
 * block and docs/effects.md with it. A static_assert checks the bound of each
 * value that has one, beside it, or in the source file where the bound needs
 * the constants of that file.
 */
struct SpiderSettings {
  static constexpr uint16_t kMillisecondsPerStep{60u};
  // The steps in which it lets itself down, and climbs up again, and those it
  // waits below and above.
  static constexpr uint8_t kClimbSteps{40u};
  static_assert(kClimbSteps > 0u, "a way to climb");
  static constexpr uint8_t kWaitSteps{24u};
};

}  // namespace internal
/*! \endcond */

/*!
 * \brief A spider that lets itself down from the ceiling on its thread, waits,
 *        and climbs up again, its eight legs kicking on the way.
 *
 * Each way takes 2.4 s and each wait 1.44 s, a step each 60 ms. An animation
 * for a Player. 3 bytes of RAM and a byte of padding on a processor of 32 bits.
 */
class Spider {
 public:
  /*!
   * \brief Makes the effect, which steps each `milliseconds_per_step`.
   *
   * \param[in] milliseconds_per_step The time of a step, its own 60 ms where
   *                                  left out; 0 for a step at each
   *                                  Player::Update() but the first.
   */
  explicit Spider(uint16_t milliseconds_per_step =
                      internal::SpiderSettings::kMillisecondsPerStep);

  /*! \brief Lets the spider down, or climbs, by a part of its way, or waits. */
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

#endif  // LEDCUBE_SRC_LEDCUBE_EFFECT_SPIDER_H_
