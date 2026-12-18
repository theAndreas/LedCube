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
#include "ledcube/picture/Picture.h"

namespace ledcube {

/*!
 * \brief Rain of streaks, as in the film "The Matrix": the drops of Rain, each
 *        with a tail above it.
 *
 * On a frame the tail is two voxels long, for a length in place of a
 * brightness; on a picture, four voxels that fade, at levels 6, 3, 2 and 1
 * below the head's full level. Its chance from the generator that
 * SeedEffects() seeds. An animation for a Player. 25 bytes of RAM.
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

  /*!
   * \brief Draws the streaks on `picture`, which it darkens first, with tails
   *        that fade.
   *
   * Where two streaks fall in a column, a voxel of both keeps the brighter
   * level.
   *
   * \param[in,out] picture The picture to draw on.
   */
  void Draw(Picture& picture) const;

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
