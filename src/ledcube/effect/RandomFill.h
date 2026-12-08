// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

/*!
 * \file
 * \brief RandomFill, voxels lit at random until the cube is full, then darkened
 *        at random until it is dark.
 */

#ifndef LEDCUBE_SRC_LEDCUBE_EFFECT_RANDOMFILL_H_
#define LEDCUBE_SRC_LEDCUBE_EFFECT_RANDOMFILL_H_

#include <stdint.h>

#include "ledcube/Frame.h"

namespace ledcube {

/*!
 * \brief Lights the voxels in an order of chance until the cube is full, then
 *        darkens them in another until it is dark.
 *
 * Each voxel exactly once each way, 8 a step of 30 ms: 64 steps to fill and
 * 64 to darken, 3.8 s, then it is done, which a Playlist entry's runs repeat.
 * The orders are those of internal::VoxelOrder, from starts of chance that
 * SeedEffects() seeds, drawn at the first step, so that a Playlist that holds
 * it is still made when compiling (M-5). It keeps no frame of its own: it
 * draws the voxels of its order so far each time, some 3.7 ms on the Uno at
 * the most, of the 10 ms of a frame. An animation, as Animation.h says, for a
 * Player. 7 bytes of RAM.
 */
class RandomFill {
 public:
  /*!
   * \brief Lights or darkens 8 voxels more; once done, it stays dark. The first
   *        step draws the starts of the two orders.
   */
  void Step();

  /*!
   * \brief Draws the voxels lit so far on `frame`, all it finds replaced.
   *
   * \param[in,out] frame The frame to draw on.
   */
  void Draw(Frame& frame) const;

  /*! \brief Returns whether it has filled the cube and darkened it again. */
  bool IsDone() const { return phase_ == Phase::kDone; }

  /*! \brief Returns the time of a step, 30 ms. */
  static constexpr uint16_t GetMillisecondsPerStep() {
    return kMillisecondsPerStep;
  }

 private:
  static constexpr uint16_t kMillisecondsPerStep{30u};

  enum class Phase : uint8_t { kFilling, kDarkening, kDone };

  void StepFilling();
  void StepDarkening();
  bool CountsAll();

  Phase phase_{Phase::kFilling};
  // The starts of the two orders, states of the LFSR, 1 to 511; 0 until the
  // first step draws them.
  uint16_t fill_start_{0u};
  uint16_t darken_start_{0u};
  // The voxels lit, or darkened, so far in the phase.
  uint16_t done_so_far_{0u};
};

}  // namespace ledcube

#endif  // LEDCUBE_SRC_LEDCUBE_EFFECT_RANDOMFILL_H_
