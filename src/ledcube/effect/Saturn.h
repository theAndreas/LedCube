// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

/*!
 * \file
 * \brief Saturn, a planet with a ring that wobbles about it.
 */

#ifndef LEDCUBE_SRC_LEDCUBE_EFFECT_SATURN_H_
#define LEDCUBE_SRC_LEDCUBE_EFFECT_SATURN_H_

#include <stdint.h>

#include "ledcube/Frame.h"

namespace ledcube {

/*! \cond */
namespace internal {

/*
 * The configuration of Saturn: a value is changed here, and the class's
 * block and docs/effects.md with it. A static_assert checks the bound of each
 * value that has one, beside it, or in the source file where the bound needs
 * the constants of that file.
 */
struct SaturnSettings {
  static constexpr uint16_t kMillisecondsPerStep{40u};
  // In 256ths of a turn: how far the ring's tilt goes round on a step, and how
  // far it is tilted.
  static constexpr uint8_t kAnglePerStep{2u};
  static constexpr uint8_t kTilt{18u};
};

}  // namespace internal
/*! \endcond */

/*!
 * \brief A planet with a tilted ring about it, whose tilt goes round and round,
 *        as that of a coin that comes to rest.
 *
 * The ring is tilted by 25 degrees, and its highest point goes round once in
 * 5.12 s, a step each 40 ms. An animation for a Player. 3 bytes of RAM and a
 * byte of padding on a processor of 32 bits. In flash Sine() with its table of
 * 65 bytes, unless the sketch has it.
 */
class Saturn {
 public:
  /*!
   * \brief Makes the effect, which steps each `milliseconds_per_step`.
   *
   * \param[in] milliseconds_per_step The time of a step, its own 40 ms where
   *                                  left out; 0 for a step at each
   *                                  Player::Update() but the first.
   */
  explicit Saturn(uint16_t milliseconds_per_step =
                      internal::SaturnSettings::kMillisecondsPerStep);

  /*! \brief Turns the tilt of the ring on. */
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
  uint8_t angle_{0u};
  uint16_t milliseconds_per_step_;
};

}  // namespace ledcube

#endif  // LEDCUBE_SRC_LEDCUBE_EFFECT_SATURN_H_
