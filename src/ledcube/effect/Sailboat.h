// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

/*!
 * \file
 * \brief Sailboat, a boat that sails over the waves.
 */

#ifndef LEDCUBE_SRC_LEDCUBE_EFFECT_SAILBOAT_H_
#define LEDCUBE_SRC_LEDCUBE_EFFECT_SAILBOAT_H_

#include <stdint.h>

#include "ledcube/Frame.h"

namespace ledcube {

/*! \cond */
namespace internal {

/*
 * The configuration of Sailboat: a value is changed here, and the class's
 * block and docs/effects.md with it. A static_assert checks the bound of each
 * value that has one, beside it, or in the source file where the bound needs
 * the constants of that file.
 */
struct SailboatSettings {
  static constexpr uint16_t kMillisecondsPerStep{40u};
  // In 256ths of a wave, which is as long as the cube: how far the waves run on
  // a step.
  static constexpr uint8_t kAnglePerStep{3u};
};

}  // namespace internal
/*! \endcond */

/*!
 * \brief A sailboat on the waves, which rises and pitches with each that passes
 *        under it.
 *
 * A wave runs through the cube in some 3.4 s, a step each 40 ms. Seen from the
 * side. An animation for a Player. 3 bytes of RAM and a byte of padding on a
 * processor of 32 bits. In flash Sine() with its table of 65 bytes, unless the
 * sketch has it.
 */
class Sailboat {
 public:
  /*!
   * \brief Makes the effect, which steps each `milliseconds_per_step`.
   *
   * \param[in] milliseconds_per_step The time of a step, its own 40 ms where
   *                                  left out; 0 for a step at each
   *                                  Player::Update() but the first.
   */
  explicit Sailboat(uint16_t milliseconds_per_step =
                        internal::SailboatSettings::kMillisecondsPerStep);

  /*! \brief Runs the waves on. */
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
  uint8_t phase_{0u};
  uint16_t milliseconds_per_step_;
};

}  // namespace ledcube

#endif  // LEDCUBE_SRC_LEDCUBE_EFFECT_SAILBOAT_H_
