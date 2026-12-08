// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

/*!
 * \file
 * \brief Equalizer, bars that jump and spring back as those of a spectrum do.
 */

#ifndef LEDCUBE_SRC_LEDCUBE_EFFECT_EQUALIZER_H_
#define LEDCUBE_SRC_LEDCUBE_EFFECT_EQUALIZER_H_

#include <Utl.h>
#include <stdint.h>
#include <utl/array.h>

#include "ledcube/Frame.h"

namespace ledcube {

/*!
 * \brief Sixteen bars of 2 x 2 columns, in a square of 4 x 4, that rise from
 *        the bottom as the bars of a spectrum do: at each step, a bar jumps to
 *        a height of chance, 0 to 8 voxels, where that is higher, and otherwise
 *        springs back a voxel.
 *
 * The height drawn is the lower of two, so that a bar mostly stands at 2 to 5
 * and now and then peaks.
 *
 * The heights from the generator that SeedEffects() seeds, with no
 * microphone. A step each 80 ms; it plays on, never done, and a Playlist ends
 * it after the seconds of its entry. An animation, as Animation.h says, for a
 * Player. 16 bytes of RAM, a byte a bar.
 */
class Equalizer {
 public:
  /*! \brief Lets each bar jump to a height of chance or spring back. */
  void Step();

  /*!
   * \brief Draws the bars on `frame`, which it darkens first.
   *
   * \param[in,out] frame The frame to draw on.
   */
  void Draw(Frame& frame) const;

  /*! \brief Returns false: the bars play on and on. */
  static constexpr bool IsDone() { return false; }

  /*! \brief Returns the time of a step, 80 ms. */
  static constexpr uint16_t GetMillisecondsPerStep() {
    return kMillisecondsPerStep;
  }

 private:
  static constexpr uint16_t kMillisecondsPerStep{80u};
  static constexpr uint8_t kBars{16u};

  // The height of each bar, along x first, then y.
  utl::array<uint8_t, kBars> heights_{};
};

}  // namespace ledcube

#endif  // LEDCUBE_SRC_LEDCUBE_EFFECT_EQUALIZER_H_
