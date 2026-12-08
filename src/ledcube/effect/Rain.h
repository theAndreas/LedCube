// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

/*!
 * \file
 * \brief Rain, drops that fall through the cube.
 */

#ifndef LEDCUBE_SRC_LEDCUBE_EFFECT_RAIN_H_
#define LEDCUBE_SRC_LEDCUBE_EFFECT_RAIN_H_

#include <Utl.h>
#include <stdint.h>
#include <utl/array.h>

#include "ledcube/Frame.h"

namespace ledcube {

/*!
 * \brief Twelve drops that fall through the cube, a voxel each, a layer a step,
 *        and come in again at the top of another column once they reached the
 *        bottom.
 *
 * Each drop waits 1 to 8 steps above the cube before it comes in, so that
 * they fall at different times, in columns of chance: from the generator that
 * SeedEffects() seeds, drawn at the first step, so that a Playlist that holds
 * it is still made when compiling (M-5). A step each 60 ms; it rains on,
 * never done, and a Playlist ends it after the seconds of its entry. An
 * animation, as Animation.h says, for a Player. 25 bytes of RAM, 2 a drop.
 */
class Rain {
 public:
  /*!
   * \brief Lets each drop fall a layer, or come in again after the bottom; at
   *        the first step, puts each above a column of chance first.
   */
  void Step();

  /*!
   * \brief Draws the drops in the cube on `frame`, which it darkens first.
   *
   * \param[in,out] frame The frame to draw on.
   */
  void Draw(Frame& frame) const;

  /*! \brief Returns false: rain falls on and on. */
  static constexpr bool IsDone() { return false; }

  /*! \brief Returns the time of a step, 60 ms. */
  static constexpr uint16_t GetMillisecondsPerStep() {
    return kMillisecondsPerStep;
  }

 private:
  static constexpr uint16_t kMillisecondsPerStep{60u};
  static constexpr uint8_t kDrops{12u};

  struct Drop {
    // x in its lowest 3 bits, y above them.
    uint8_t column;
    // 0 to 7 in the cube, 8 to 15 waiting above it.
    uint8_t height;
  };

  static Drop Anew();

  utl::array<Drop, kDrops> drops_{};
  // Whether the first step has put the drops above their columns.
  bool started_{false};
};

}  // namespace ledcube

#endif  // LEDCUBE_SRC_LEDCUBE_EFFECT_RAIN_H_
