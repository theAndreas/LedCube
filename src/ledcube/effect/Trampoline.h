// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

/*!
 * \file
 * \brief Trampoline, a ball that jumps on a trampoline.
 */

#ifndef LEDCUBE_SRC_LEDCUBE_EFFECT_TRAMPOLINE_H_
#define LEDCUBE_SRC_LEDCUBE_EFFECT_TRAMPOLINE_H_

#include <stdint.h>

#include "ledcube/Frame.h"

namespace ledcube {

/*! \cond */
namespace internal {

/*
 * The configuration of Trampoline: a value is changed here, and the class's
 * block and docs/effects.md with it. A static_assert checks the bound of each
 * value that has one, beside it, or in the source file where the bound needs
 * the constants of that file.
 */
struct TrampolineSettings {
  static constexpr uint16_t kMillisecondsPerStep{30u};
  // The steps the ball is in the air, and those it presses the sheet down.
  static constexpr uint8_t kAirSteps{24u};
  static_assert(kAirSteps >= 2u, "a jump that rises and falls");
  static constexpr uint8_t kSheetSteps{8u};
  static_assert(kSheetSteps >= 2u, "a sheet that gives way and springs back");
};

}  // namespace internal
/*! \endcond */

/*!
 * \brief A ball that jumps on a trampoline, whose sheet gives way under it and
 *        throws it up again.
 *
 * A jump takes 0.96 s, a quarter of it on the sheet, a step each 30 ms. An
 * animation for a Player. 3 bytes of RAM and a byte of padding on a processor
 * of 32 bits.
 */
class Trampoline {
 public:
  /*!
   * \brief Makes the effect, which steps each `milliseconds_per_step`.
   *
   * \param[in] milliseconds_per_step The time of a step, its own 30 ms where
   *                                  left out; 0 for a step at each
   *                                  Player::Update() but the first.
   */
  explicit Trampoline(uint16_t milliseconds_per_step =
                          internal::TrampolineSettings::kMillisecondsPerStep);

  /*! \brief Lets the ball fly on, or the sheet give way. */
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
  uint8_t step_{0u};
  uint16_t milliseconds_per_step_;
};

}  // namespace ledcube

#endif  // LEDCUBE_SRC_LEDCUBE_EFFECT_TRAMPOLINE_H_
