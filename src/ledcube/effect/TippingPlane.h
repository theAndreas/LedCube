// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

/*!
 * \file
 * \brief TippingPlane, a plane that turns about a horizontal axis through the
 *        center.
 */

#ifndef LEDCUBE_SRC_LEDCUBE_EFFECT_TIPPINGPLANE_H_
#define LEDCUBE_SRC_LEDCUBE_EFFECT_TIPPINGPLANE_H_

#include <stdint.h>

#include "ledcube/Frame.h"

namespace ledcube {

/*! \cond */
namespace internal {

/*
 * The configuration of TippingPlane: a value is changed here, and the class's
 * block and docs/effects.md with it. A static_assert checks the bound of each
 * value that has one, beside it, or in the source file where the bound needs
 * the constants of that file.
 */
struct TippingPlaneSettings {
  static constexpr uint16_t kMillisecondsPerStep{30u};
  // The angle it turns on a step, in 256ths of a turn.
  static constexpr uint8_t kAnglePerStep{4u};
};

}  // namespace internal
/*! \endcond */

/*!
 * \brief A plane through the center of the cube that turns about the axis along
 *        x, tipping over and over.
 *
 * SpinningPlane laid on its side: at the start it lies level, a quarter turn
 * later it stands upright. It turns once each 1.9 s. An animation for a Player.
 * 3 bytes of RAM. In flash Sine() with its table of 65 bytes, unless the sketch
 * has it.
 */
class TippingPlane {
 public:
  /*!
   * \brief Makes the effect, which steps each `milliseconds_per_step`.
   *
   * \param[in] milliseconds_per_step The time of a step, its own 30 ms where
   *                                  left out; 0 for a step at each
   *                                  Player::Update() but the first.
   */
  explicit TippingPlane(
      uint16_t milliseconds_per_step =
          internal::TippingPlaneSettings::kMillisecondsPerStep);

  /*!
   * \brief Turns the plane by 4 of the 256ths of a turn.
   */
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
  // The angle it has turned, in 256ths of a turn.
  uint8_t angle_{0u};
  uint16_t milliseconds_per_step_;
};

}  // namespace ledcube

#endif  // LEDCUBE_SRC_LEDCUBE_EFFECT_TIPPINGPLANE_H_
