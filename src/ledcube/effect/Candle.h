// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

/*!
 * \file
 * \brief Candle, a candle that burns down.
 */

#ifndef LEDCUBE_SRC_LEDCUBE_EFFECT_CANDLE_H_
#define LEDCUBE_SRC_LEDCUBE_EFFECT_CANDLE_H_

#include <stdint.h>

#include "ledcube/Frame.h"

namespace ledcube {

/*! \cond */
namespace internal {

/*
 * The configuration of Candle: a value is changed here, and the class's
 * block and docs/effects.md with it. A static_assert checks the bound of each
 * value that has one, beside it, or in the source file where the bound needs
 * the constants of that file.
 */
struct CandleSettings {
  static constexpr uint16_t kMillisecondsPerStep{60u};
  // The steps in which it burns down by a layer.
  static constexpr uint8_t kStepsPerLayer{64u};
  static_assert(kStepsPerLayer > 0u, "a candle that burns");
  // One in how many steps the flame flickers.
  static constexpr uint8_t kStepsPerFlicker{3u};
  static_assert(kStepsPerFlicker > 0u, "a chance to flicker");
};

// The layers of a new candle.
constexpr uint8_t kLayersOfACandle{4u};
// The corner along x and y of a flame that does not lean.
constexpr uint8_t kFlameUpright{3u};

}  // namespace internal
/*! \endcond */

/*!
 * \brief A candle whose flame flickers, and which burns down and is then
 *        replaced by a new one.
 *
 * The flame leans aside and grows taller or smaller by chance, on one step of
 * three. The candle loses a layer of its four each 3.84 s, so that a new one
 * stands there after 15.4 s, a step each 60 ms. Its chance is from the
 * generator that SeedEffects() seeds. An animation for a Player. 7 bytes of RAM
 * and a byte of padding on a processor of 32 bits. In flash DrawCircle()
 * and DrawBox(), unless the sketch has them.
 */
class Candle {
 public:
  /*!
   * \brief Makes the effect, which steps each `milliseconds_per_step`.
   *
   * \param[in] milliseconds_per_step The time of a step, its own 60 ms where
   *                                  left out; 0 for a step at each
   *                                  Player::Update() but the first.
   */
  explicit Candle(uint16_t milliseconds_per_step =
                      internal::CandleSettings::kMillisecondsPerStep);

  /*! \brief Burns the candle down, and lets its flame flicker. */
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
  // The layers left of the candle, and the steps the uppermost has burnt.
  uint8_t layers_{internal::kLayersOfACandle};
  uint8_t burnt_{0u};
  // Where the corner of the leaning part of the flame is, 2 to 4 along x and y.
  uint8_t flame_x_{internal::kFlameUpright};
  uint8_t flame_y_{internal::kFlameUpright};
  bool is_tall_{true};
  uint16_t milliseconds_per_step_;
};

}  // namespace ledcube

#endif  // LEDCUBE_SRC_LEDCUBE_EFFECT_CANDLE_H_
