// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

/*!
 * \file
 * \brief DigitalRain, streaks that fall through the cube with a tail.
 */

#ifndef LEDCUBE_SRC_LEDCUBE_EFFECT_DIGITALRAIN_H_
#define LEDCUBE_SRC_LEDCUBE_EFFECT_DIGITALRAIN_H_

#include <stdint.h>

#include "ledcube/Frame.h"
#include "ledcube/effect/Drops.h"

namespace ledcube {

/*!
 * \brief Rain of streaks, as in the film "The Matrix": the drops of Rain, each
 *        with a tail of two voxels above it, a length for the brightness the
 *        cube has not.
 *
 * A step each 50 ms; it falls on, never done, and a Playlist ends it after
 * the seconds of its entry. Its chance from the generator that SeedEffects()
 * seeds. An animation, as Animation.h says, for a Player. 25 bytes of RAM.
 */
class DigitalRain {
 public:
  /*!
   * \brief Lets each streak fall a layer, or come in again after the bottom.
   */
  void Step();

  /*!
   * \brief Draws the streaks on `frame`, which it darkens first.
   *
   * \param[in,out] frame The frame to draw on.
   */
  void Draw(Frame& frame) const;

  /*! \brief Returns false: digital rain falls on and on. */
  static constexpr bool IsDone() { return false; }

  /*! \brief Returns the time of a step, 50 ms. */
  static constexpr uint16_t GetMillisecondsPerStep() {
    return kMillisecondsPerStep;
  }

 private:
  static constexpr uint16_t kMillisecondsPerStep{50u};

  internal::Drops drops_{};
};

}  // namespace ledcube

#endif  // LEDCUBE_SRC_LEDCUBE_EFFECT_DIGITALRAIN_H_
