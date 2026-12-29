// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

/*!
 * \file
 * \brief MengerSponge, a cube out of which smaller and smaller tunnels are cut.
 */

#ifndef LEDCUBE_SRC_LEDCUBE_EFFECT_MENGERSPONGE_H_
#define LEDCUBE_SRC_LEDCUBE_EFFECT_MENGERSPONGE_H_

#include <stdint.h>

#include "ledcube/Frame.h"

namespace ledcube {

/*! \cond */
namespace internal {

/*
 * The configuration of MengerSponge: a value is changed here, and the class's
 * block and docs/effects.md with it. A static_assert checks the bound of each
 * value that has one, beside it, or in the source file where the bound needs
 * the constants of that file.
 */
struct MengerSpongeSettings {
  static constexpr uint16_t kMillisecondsPerStep{80u};
  // The steps in which it stays a sponge, and in which its tunnels alone are
  // seen; and in which the cube stays whole.
  static constexpr uint8_t kSpongeSteps{24u};
  static constexpr uint8_t kTunnelSteps{24u};
  static constexpr uint8_t kWholeSteps{8u};
};

}  // namespace internal
/*! \endcond */

/*!
 * \brief A Menger sponge: tunnels are cut through a cube along each axis, first
 *        a wide one through its middle, then narrow ones about it.
 *
 * As a side of 8 voxels has no thirds, it is parted into 3, 2 and 3, and each 3
 * into 1, 1 and 1. The six cuts take 3.84 s. After 1.92 s the sponge turns
 * inside out, so that its tunnels alone are lit, for as long; then these draw
 * back, the last cut first, and the cube fills again from the ground: 12.8 s in
 * all, a step each 80 ms. An animation for a Player. 3 bytes of RAM and a
 * byte of padding on a processor of 32 bits.
 */
class MengerSponge {
 public:
  /*!
   * \brief Makes the effect, which steps each `milliseconds_per_step`.
   *
   * \param[in] milliseconds_per_step The time of a step, its own 80 ms where
   *                                  left out; 0 for a step at each
   *                                  Player::Update() but the first.
   */
  explicit MengerSponge(
      uint16_t milliseconds_per_step =
          internal::MengerSpongeSettings::kMillisecondsPerStep);

  /*! \brief Cuts, draws a tunnel out or fills the cube on. */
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

#endif  // LEDCUBE_SRC_LEDCUBE_EFFECT_MENGERSPONGE_H_
