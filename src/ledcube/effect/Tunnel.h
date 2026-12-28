// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

/*!
 * \file
 * \brief Tunnel, a flight through a tunnel that winds.
 */

#ifndef LEDCUBE_SRC_LEDCUBE_EFFECT_TUNNEL_H_
#define LEDCUBE_SRC_LEDCUBE_EFFECT_TUNNEL_H_

#include <stdint.h>

#include "ledcube/Frame.h"

namespace ledcube {

/*! \cond */
namespace internal {

/*
 * The configuration of Tunnel: a value is changed here, and the class's block
 * and docs/effects.md with it. A static_assert checks the bound of each value
 * that has one, beside it, or in the source file where the bound needs the
 * constants of that file.
 */
struct TunnelSettings {
  static constexpr uint16_t kMillisecondsPerStep{80u};
  // How fast the far end of the tunnel sways sideways and up and down, in
  // 256ths of a sway a step.
  static constexpr uint8_t kSwayPerStep{3u};
  static constexpr uint8_t kRisePerStep{2u};
  // How far a plane further back is ahead in the sway, in 256ths.
  static constexpr uint8_t kBendPerPlane{14u};
};

// The planes from one ring to the next.
constexpr uint8_t kPlanesPerRing{3u};

// The voxels from one side of a ring in the plane at `x` to the other: the
// further back, the smaller it looks.
constexpr uint8_t TunnelReachAt(uint8_t x) {
  return static_cast<uint8_t>(kLastCoordinate - ((x + 1u) / 2u));
}

}  // namespace internal
/*! \endcond */

/*!
 * \brief A flight through a tunnel that winds: rings that come from the back to
 *        the front and grow on the way.
 *
 * Seen from the front. A ring lies in every third plane and comes a plane
 * nearer each step, from four voxels wide at the back to the cube's width at
 * the front; the far end sways sideways and up and down, each at a pace of its
 * own, so that the tunnel seems to wind. A step each 80 ms. An animation for a
 * Player. 4 bytes of RAM. In flash Sine() with its table of 65 bytes, unless
 * the sketch has it.
 */
class Tunnel {
 public:
  /*!
   * \brief Makes the effect, which steps each `milliseconds_per_step`.
   *
   * \param[in] milliseconds_per_step The time of a step, its own 80 ms where
   *                                  left out; 0 for a step at each
   *                                  Player::Update() but the first.
   */
  explicit Tunnel(uint16_t milliseconds_per_step =
                      internal::TunnelSettings::kMillisecondsPerStep);

  /*!
   * \brief Flies on by a plane.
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
  // The steps gone by, which wrap around with the rings and the sways.
  uint16_t step_{0u};
  uint16_t milliseconds_per_step_;
};

}  // namespace ledcube

#endif  // LEDCUBE_SRC_LEDCUBE_EFFECT_TUNNEL_H_
