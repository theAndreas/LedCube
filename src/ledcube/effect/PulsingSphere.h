// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

/*!
 * \file
 * \brief PulsingSphere, the shell of a sphere that grows from the center and
 *        shrinks.
 */

#ifndef LEDCUBE_SRC_LEDCUBE_EFFECT_PULSINGSPHERE_H_
#define LEDCUBE_SRC_LEDCUBE_EFFECT_PULSINGSPHERE_H_

#include <stdint.h>

#include "ledcube/Frame.h"
#include "ledcube/effect/BackAndForth.h"

namespace ledcube {

/*! \cond */
namespace internal {

/*
 * The configuration of PulsingSphere: a value is changed here, and the class's
 * block and the README with it. A static_assert checks the bound of each value
 * that has one, beside it, or in the source file where the bound needs the
 * constants of that file.
 */
struct PulsingSphereSettings {
  static constexpr uint16_t kMillisecondsPerStep{80u};
  // The radius at its least, and the most it grows by, in half voxels.
  static constexpr uint8_t kLeastRadius{3u};
  static constexpr uint8_t kMostGrown{5u};
  static_assert(kMostGrown > 0u, "a sphere that grows, so that it turns back");
};

}  // namespace internal
/*! \endcond */

/*!
 * \brief The shell of a sphere about the center, whose radius grows half a
 *        voxel a step, from the eight voxels about the center until it touches
 *        the faces of the cube, and shrinks back.
 *
 * The variant of PulsingCube with a sphere. Its radius runs from 3 half voxels,
 * the eight voxels about the center, which 2 would show as well, to 8. A
 * pulse takes 10 steps, 0.8 s. An animation for a Player. 6 bytes of RAM; it
 * draws by DrawSphere().
 */
class PulsingSphere {
 public:
  /*! \brief Makes the effect, which steps each 80 ms. */
  PulsingSphere() = default;

  /*!
   * \brief Makes the effect, which steps each `milliseconds_per_step`.
   *
   * \param[in] milliseconds_per_step The time of a step; 0 for a step at each
   *                                  Player::Update() but the first.
   */
  explicit PulsingSphere(uint16_t milliseconds_per_step);

  /*! \brief Grows or shrinks the sphere by half a voxel. */
  void Step();

  /*!
   * \brief Draws the shell on `frame`, which it darkens first.
   *
   * \param[in,out] frame The frame to draw on.
   */
  void Draw(Frame& frame) const;

  /*! \brief Returns whether it has grown and shrunk back to the center. */
  bool IsDone() const { return done_; }

  /*! \brief Returns the time of a step, as it was made with. */
  uint16_t GetMillisecondsPerStep() const { return milliseconds_per_step_; }

 private:
  internal::BackAndForth bounce_{internal::PulsingSphereSettings::kMostGrown};
  bool done_{false};
  uint16_t milliseconds_per_step_{
      internal::PulsingSphereSettings::kMillisecondsPerStep};
};

}  // namespace ledcube

#endif  // LEDCUBE_SRC_LEDCUBE_EFFECT_PULSINGSPHERE_H_
