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

/*! \cond */
namespace internal {

/*
 * The configuration of Equalizer: a value is changed here, and the class's
 * block and docs/effects.md with it. A static_assert checks the bound of each
 * value that has one, beside it, or in the source file where the bound needs
 * the constants of that file.
 */
struct EqualizerSettings {
  static constexpr uint16_t kMillisecondsPerStep{80u};
};

}  // namespace internal
/*! \endcond */

/*!
 * \brief Sixteen bars of 2 x 2 columns, in a square of 4 x 4, that rise from
 *        the bottom and spring back as the bars of a spectrum do.
 *
 * The heights from the generator that SeedEffects() seeds, with no
 * microphone. An animation for a Player. 18 bytes of RAM, a byte a bar.
 */
class Equalizer {
 public:
  /*!
   * \brief Makes the effect, which steps each `milliseconds_per_step`.
   *
   * \param[in] milliseconds_per_step The time of a step, its own 80 ms where
   *                                  left out; 0 for a step at each
   *                                  Player::Update() but the first.
   */
  explicit Equalizer(uint16_t milliseconds_per_step =
                         internal::EqualizerSettings::kMillisecondsPerStep);

  /*!
   * \brief Lets each bar jump to a height of chance, 0 to 8 voxels, where that
   *        is higher, or else spring back a voxel.
   *
   * The height of chance is the lower of two, so that a bar mostly stands at 2
   * to 5 and now and then peaks.
   */
  void Step();

  /*!
   * \brief Draws the bars on `frame`, which it darkens first.
   *
   * \param[in,out] frame The frame to draw on.
   */
  void Draw(Frame& frame) const;

  /*! \brief Returns false: the bars play on and on. */
  static constexpr bool IsDone() { return false; }

  /*! \brief Returns the time of a step, as it was made with. */
  uint16_t GetMillisecondsPerStep() const { return milliseconds_per_step_; }

 private:
  static constexpr uint8_t kBars{16u};

  // The height of each bar, along x first, then y.
  utl::array<uint8_t, kBars> heights_{};
  uint16_t milliseconds_per_step_;
};

}  // namespace ledcube

#endif  // LEDCUBE_SRC_LEDCUBE_EFFECT_EQUALIZER_H_
