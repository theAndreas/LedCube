// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

/*!
 * \file
 * \brief Flag, a flag that flies in the wind.
 */

#ifndef LEDCUBE_SRC_LEDCUBE_EFFECT_FLAG_H_
#define LEDCUBE_SRC_LEDCUBE_EFFECT_FLAG_H_

#include <stdint.h>

#include "ledcube/Frame.h"

namespace ledcube {

/*! \cond */
namespace internal {

/*
 * The configuration of Flag: a value is changed here, and the class's
 * block and docs/effects.md with it. A static_assert checks the bound of each
 * value that has one, beside it, or in the source file where the bound needs
 * the constants of that file.
 */
struct FlagSettings {
  static constexpr uint16_t kMillisecondsPerStep{30u};
  // In 256ths of a wave: how far the waves run along the cloth on a step.
  static constexpr uint8_t kAnglePerStep{5u};
};

}  // namespace internal
/*! \endcond */

/*!
 * \brief A flag on its pole that flies in the wind, its waves growing from the
 *        pole to its free end.
 *
 * A wave runs by each 1.54 s, a step each 30 ms. Seen from the side. An
 * animation for a Player. 3 bytes of RAM and a byte of padding on a processor
 * of 32 bits. In flash Sine() with its table of 65 bytes, unless the sketch has
 * it.
 */
class Flag {
 public:
  /*!
   * \brief Makes the effect, which steps each `milliseconds_per_step`.
   *
   * \param[in] milliseconds_per_step The time of a step, its own 30 ms where
   *                                  left out; 0 for a step at each
   *                                  Player::Update() but the first.
   */
  explicit Flag(uint16_t milliseconds_per_step =
                    internal::FlagSettings::kMillisecondsPerStep);

  /*! \brief Runs the waves along the cloth. */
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

#endif  // LEDCUBE_SRC_LEDCUBE_EFFECT_FLAG_H_
