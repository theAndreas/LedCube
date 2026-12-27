// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

/*!
 * \file
 * \brief Jellyfish, a jellyfish that swims up through the cube.
 */

#ifndef LEDCUBE_SRC_LEDCUBE_EFFECT_JELLYFISH_H_
#define LEDCUBE_SRC_LEDCUBE_EFFECT_JELLYFISH_H_

#include <Utl.h>
#include <stdint.h>

#include "ledcube/Frame.h"

namespace ledcube {

/*! \cond */
namespace internal {

// A pulse of the bell, in the 256ths its phase is counted in.
constexpr uint16_t kWholePulse{256u};

/*
 * The configuration of Jellyfish: a value is changed here, and the class's
 * block and docs/effects.md with it. A static_assert checks the bound of each
 * value that has one, beside it, or in the source file where the bound needs
 * the constants of that file.
 */
struct JellyfishSettings {
  static constexpr uint16_t kMillisecondsPerStep{40u};
  // The steps of a pulse of its bell.
  static constexpr uint8_t kStepsPerPulse{32u};
  static_assert((kStepsPerPulse > 0u) && ((kWholePulse % kStepsPerPulse) == 0u),
                "a pulse of whole steps, its phase in 256ths");
  // How far a voxel of a tentacle lags behind the one above it, in 256ths of a
  // pulse.
  static constexpr uint8_t kLag{32u};
};

// The steps until it has swum out of the cube: six pulses and a half.
constexpr uint8_t kJellyfishSteps{(JellyfishSettings::kStepsPerPulse * 13u) /
                                  2u};

}  // namespace internal
/*! \endcond */

/*!
 * \brief A jellyfish that swims up through the cube, its bell pulsing and its
 *        four tentacles trailing.
 *
 * The rim of its bell is as wide as the cube when open and narrows to four
 * voxels in half a pulse, which drives it two layers up; it opens again in the
 * other half, a pulse each 1.28 s. The tentacles hang four layers down from the
 * rim and follow it late, the later the further down. It comes in at the bottom
 * and is done dark after 8.32 s, once it has left at the top. An animation for
 * a Player. 3 bytes of RAM. In flash Sine() with its table of 65 bytes, unless
 * the sketch has it.
 */
class Jellyfish {
 public:
  /*!
   * \brief Makes the effect, which steps each `milliseconds_per_step`.
   *
   * \param[in] milliseconds_per_step The time of a step, its own 40 ms where
   *                                  left out; 0 for a step at each
   *                                  Player::Update() but the first.
   */
  explicit Jellyfish(uint16_t milliseconds_per_step =
                         internal::JellyfishSettings::kMillisecondsPerStep);

  /*! \brief Swims on by a step; once done, changes nothing. */
  void Step();

  /*!
   * \brief Draws the jellyfish on `frame`, which it darkens first.
   *
   * \param[in,out] frame The frame to draw on.
   */
  void Draw(Frame& frame) const;

  /*! \brief Returns whether it has left the cube. */
  bool IsDone() const { return step_ == internal::kJellyfishSteps; }

  /*! \brief Returns the time of a step, as it was made with. */
  uint16_t GetMillisecondsPerStep() const { return milliseconds_per_step_; }

 private:
  uint8_t step_{0u};
  uint16_t milliseconds_per_step_;
};

}  // namespace ledcube

#endif  // LEDCUBE_SRC_LEDCUBE_EFFECT_JELLYFISH_H_
