// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

/*!
 * \file
 * \brief Metronome, a metronome whose weight sets its beat.
 */

#ifndef LEDCUBE_SRC_LEDCUBE_EFFECT_METRONOME_H_
#define LEDCUBE_SRC_LEDCUBE_EFFECT_METRONOME_H_

#include <stdint.h>

#include "ledcube/Frame.h"

namespace ledcube {

/*! \cond */
namespace internal {

/*
 * The configuration of Metronome: a value is changed here, and the class's
 * block and docs/effects.md with it. A static_assert checks the bound of each
 * value that has one, beside it, or in the source file where the bound needs
 * the constants of that file.
 */
struct MetronomeSettings {
  static constexpr uint16_t kMillisecondsPerStep{30u};
  // The swings, to and fro, until its weight is set anew.
  static constexpr uint8_t kSwingsPerBeat{3u};
  static_assert(kSwingsPerBeat > 0u, "a beat of a swing at least");
  // How many beats there are, from the slowest on.
  static constexpr uint8_t kBeats{4u};
  // In 256ths of a swing: how far the hand goes on on a step at the slowest
  // beat, and by how much farther at each faster one.
  static constexpr uint8_t kSlowest{4u};
  static constexpr uint8_t kFasterPerBeat{1u};
  static_assert(kSlowest > 0u, "a hand that swings");
};

}  // namespace internal
/*! \endcond */

/*!
 * \brief A metronome: a hand that swings before its case, slower or faster as
 *        the weight on it is higher or lower.
 *
 * The weight sinks by a voxel each three swings, from the slowest beat to the
 * fastest, and starts at the top again. A swing to and fro takes 1.92 s at the
 * slowest and 1.1 s at the fastest, a step each 30 ms. An animation for a
 * Player. 5 bytes of RAM and a byte of padding on a processor of 32 bits. In
 * flash DrawBox(), DrawLine() and Sine() with its table of 65 bytes, unless the
 * sketch has them.
 */
class Metronome {
 public:
  /*!
   * \brief Makes the effect, which steps each `milliseconds_per_step`.
   *
   * \param[in] milliseconds_per_step The time of a step, its own 30 ms where
   *                                  left out; 0 for a step at each
   *                                  Player::Update() but the first.
   */
  explicit Metronome(uint16_t milliseconds_per_step =
                         internal::MetronomeSettings::kMillisecondsPerStep);

  /*! \brief Swings the hand on. */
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
  // Where the hand is on its swing, the swings of this beat, and the beat.
  uint8_t angle_{0u};
  uint8_t swings_{0u};
  uint8_t beat_{0u};
  uint16_t milliseconds_per_step_;
};

}  // namespace ledcube

#endif  // LEDCUBE_SRC_LEDCUBE_EFFECT_METRONOME_H_
