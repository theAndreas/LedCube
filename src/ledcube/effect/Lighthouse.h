// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

/*!
 * \file
 * \brief Lighthouse, a lighthouse whose beam sweeps over the sea.
 */

#ifndef LEDCUBE_SRC_LEDCUBE_EFFECT_LIGHTHOUSE_H_
#define LEDCUBE_SRC_LEDCUBE_EFFECT_LIGHTHOUSE_H_

#include <stdint.h>

#include "ledcube/Frame.h"

namespace ledcube {

/*! \cond */
namespace internal {

/*
 * The configuration of Lighthouse: a value is changed here, and the class's
 * block and docs/effects.md with it. A static_assert checks the bound of each
 * value that has one, beside it, or in the source file where the bound needs
 * the constants of that file.
 */
struct LighthouseSettings {
  static constexpr uint16_t kMillisecondsPerStep{30u};
  // In 256ths of a turn: how far the beam turns on a step, and the waves run
  // on.
  static constexpr uint8_t kAnglePerStep{2u};
};

}  // namespace internal
/*! \endcond */

/*!
 * \brief A lighthouse in the sea, whose beam turns about it and widens outward.
 *
 * The beam turns once in 3.84 s, and a wave runs across the sea in as long, a
 * step each 30 ms. An animation for a Player. 3 bytes of RAM and a byte of
 * padding on a processor of 32 bits. In flash DrawBox() and Sine() with its
 * table of 65 bytes, unless the sketch has them.
 */
class Lighthouse {
 public:
  /*!
   * \brief Makes the effect, which steps each `milliseconds_per_step`.
   *
   * \param[in] milliseconds_per_step The time of a step, its own 30 ms where
   *                                  left out; 0 for a step at each
   *                                  Player::Update() but the first.
   */
  explicit Lighthouse(uint16_t milliseconds_per_step =
                          internal::LighthouseSettings::kMillisecondsPerStep);

  /*! \brief Turns the beam on, and runs the waves on. */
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

#endif  // LEDCUBE_SRC_LEDCUBE_EFFECT_LIGHTHOUSE_H_
