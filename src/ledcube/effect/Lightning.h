// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

/*!
 * \file
 * \brief Lightning, a zigzag from the top to the bottom that flashes and goes
 *        out.
 */

#ifndef LEDCUBE_SRC_LEDCUBE_EFFECT_LIGHTNING_H_
#define LEDCUBE_SRC_LEDCUBE_EFFECT_LIGHTNING_H_

#include <Utl.h>
#include <stdint.h>
#include <utl/array.h>

#include "ledcube/Frame.h"

namespace ledcube {

/*!
 * \brief A bolt of lightning: a zigzag of four lines from the top layer to the
 *        bottom, which flashes for two steps, flickers out for one, flashes
 *        again and goes out.
 *
 * The bolt starts at x and y of 2 to 5 in the top layer and turns by up to
 * two voxels along x and y at each of its bends, at layers 5, 3 and 1, and at
 * its end in the bottom layer, kept within the cube; all by chance from the
 * generator that SeedEffects() seeds, drawn at the first step, so
 * that a Playlist that holds it is made when compiling (M-5). Done dark after
 * 10 steps of 50 ms, 0.5 s; each run of a Playlist entry strikes a new bolt.
 * An animation, as Animation.h says, for a Player. 11 bytes of RAM; in flash
 * DrawLine().
 */
class Lightning {
 public:
  /*!
   * \brief Strikes at the first step, then flashes on; once done, stays dark.
   */
  void Step();

  /*!
   * \brief Draws the bolt on `frame` while it flashes, which it darkens first.
   *
   * \param[in,out] frame The frame to draw on.
   */
  void Draw(Frame& frame) const;

  /*! \brief Returns whether it has flashed and gone out. */
  bool IsDone() const;

  /*! \brief Returns the time of a step, 50 ms. */
  static constexpr uint16_t GetMillisecondsPerStep() {
    return kMillisecondsPerStep;
  }

 private:
  static constexpr uint16_t kMillisecondsPerStep{50u};
  // The bolt's ends and bends.
  static constexpr uint8_t kPoints{5u};

  void Strike();

  // The x and y of each point, from the top down.
  utl::array<uint8_t, kPoints> xs_{};
  utl::array<uint8_t, kPoints> ys_{};
  // The steps made, 0 before it strikes.
  uint8_t steps_{0u};
};

}  // namespace ledcube

#endif  // LEDCUBE_SRC_LEDCUBE_EFFECT_LIGHTNING_H_
