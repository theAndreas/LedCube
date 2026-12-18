// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

/*!
 * \file
 * \brief Fire, embers that flicker on the bottom and sparks that rise.
 */

#ifndef LEDCUBE_SRC_LEDCUBE_EFFECT_FIRE_H_
#define LEDCUBE_SRC_LEDCUBE_EFFECT_FIRE_H_

#include <Utl.h>
#include <stdint.h>
#include <utl/array.h>

#include "ledcube/Frame.h"

namespace ledcube {

/*!
 * \brief A fire: embers on the bottom layer, each lit by chance anew at each
 *        step, and six sparks that rise from them, a layer a step, and go out
 *        the sooner the higher they get.
 *
 * At each layer a spark goes out with a chance of its height in eighths, so
 * that most go out in the lower half and few reach the top; one that is out
 * comes in again above a column of chance with a chance of a quarter a step.
 * Half the embers are lit, on the average. It draws its chance from the
 * generator that SeedEffects() seeds. An animation for a Player. 26 bytes of
 * RAM.
 */
class Fire {
 public:
  /*!
   * \brief Lights the embers anew, lets each spark rise a layer or go out, and
   *        lets a spark that is out come in again.
   */
  void Step();

  /*!
   * \brief Draws the embers and the sparks on `frame`, which it darkens first.
   *
   * \param[in,out] frame The frame to draw on.
   */
  void Draw(Frame& frame) const;

  /*! \brief Returns false: the fire burns on and on. */
  static constexpr bool IsDone() { return false; }

  /*! \brief Returns the time of a step, 80 ms. */
  static constexpr uint16_t GetMillisecondsPerStep() {
    return kMillisecondsPerStep;
  }

 private:
  static constexpr uint16_t kMillisecondsPerStep{80u};
  static constexpr uint8_t kSparks{6u};

  // The embers along x, a bit each, of each y of the bottom layer.
  utl::array<uint8_t, kLedsPerSide> embers_{};
  // Each spark at its x, y and layer, 1 to 7; at layer 0 while it is out.
  utl::array<Voxel, kSparks> sparks_{};
};

}  // namespace ledcube

#endif  // LEDCUBE_SRC_LEDCUBE_EFFECT_FIRE_H_
