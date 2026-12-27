// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

/*!
 * \file
 * \brief Starfield, stars that fly past the viewer.
 */

#ifndef LEDCUBE_SRC_LEDCUBE_EFFECT_STARFIELD_H_
#define LEDCUBE_SRC_LEDCUBE_EFFECT_STARFIELD_H_

#include <stdint.h>

#include "ledcube/Frame.h"
#include "ledcube/effect/Drops.h"

namespace ledcube {

/*! \cond */
namespace internal {

/*
 * The configuration of Starfield: a value is changed here, and the class's
 * block and docs/effects.md with it. A static_assert checks the bound of each
 * value that has one, beside it, or in the source file where the bound needs
 * the constants of that file.
 */
struct StarfieldSettings {
  static constexpr uint16_t kMillisecondsPerStep{60u};
  // How far the viewer is before the front face, in voxels: the nearer, the
  // closer to the middle the stars come out of the back.
  static constexpr uint8_t kViewer{3u};
  static_assert(kViewer > 0u, "a star at the front is before the viewer");
};

}  // namespace internal
/*! \endcond */

/*!
 * \brief Twelve stars that come out of the middle of the back and fly to the
 *        front, ever faster outward, as seen from a ship among them.
 *
 * Each is a voxel, comes a voxel nearer a step and leaves at a place of chance
 * on the front face, from the generator that SeedEffects() seeds; another then
 * comes in 1 to 8 steps later. To be seen from the front, the face at x 0. An
 * animation for a Player. 27 bytes of RAM, 2 a star.
 */
class Starfield {
 public:
  /*!
   * \brief Makes the effect, which steps each `milliseconds_per_step`.
   *
   * \param[in] milliseconds_per_step The time of a step, its own 60 ms where
   *                                  left out; 0 for a step at each
   *                                  Player::Update() but the first.
   */
  explicit Starfield(uint16_t milliseconds_per_step =
                         internal::StarfieldSettings::kMillisecondsPerStep);

  /*!
   * \brief Lets each star come a voxel nearer, or another come in after the
   *        front.
   */
  void Step();

  /*!
   * \brief Draws the stars in the cube on `frame`, which it darkens first.
   *
   * \param[in,out] frame The frame to draw on.
   */
  void Draw(Frame& frame) const;

  /*! \brief Returns false: it runs on and on. */
  static constexpr bool IsDone() { return false; }

  /*! \brief Returns the time of a step, as it was made with. */
  uint16_t GetMillisecondsPerStep() const { return milliseconds_per_step_; }

 private:
  // A star is a drop that falls along x: its column is the place on the front
  // face it flies to, its height how far behind that face it is.
  internal::Drops stars_{};
  uint16_t milliseconds_per_step_;
};

}  // namespace ledcube

#endif  // LEDCUBE_SRC_LEDCUBE_EFFECT_STARFIELD_H_
