// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

/*!
 * \file
 * \brief PulsingCube, a cube of edges that grows from the center and shrinks.
 */

#ifndef LEDCUBE_SRC_LEDCUBE_EFFECT_PULSINGCUBE_H_
#define LEDCUBE_SRC_LEDCUBE_EFFECT_PULSINGCUBE_H_

#include <stdint.h>

#include "ledcube/Frame.h"
#include "ledcube/effect/BackAndForth.h"

namespace ledcube {

/*! \cond */
namespace internal {

/*
 * The configuration of PulsingCube: a value is changed here, and the class's
 * block and docs/effects.md with it. A static_assert checks the bound of each
 * value that has one, beside it, or in the source file where the bound needs
 * the constants of that file.
 */
struct PulsingCubeSettings {
  static constexpr uint16_t kMillisecondsPerStep{100u};
  // The voxels it grows by on each side, beyond the eight about the center.
  static constexpr uint8_t kMostGrown{3u};
  static_assert((kMostGrown > 0u) && (kMostGrown < (kLedsPerSide / 2u)),
                "a cube that grows, so that it turns back, within the cube");
};

}  // namespace internal
/*! \endcond */

/*!
 * \brief The edges of a cube about the center, which grows a voxel on each side
 *        a step, from the eight voxels about the center to the edges of the
 *        cube, and shrinks back.
 *
 * A pulse takes 6 steps, 0.6 s. An animation for a Player. 6 bytes of RAM;
 * it draws by DrawBox().
 */
class PulsingCube {
 public:
  /*!
   * \brief Makes the effect, which steps each `milliseconds_per_step`.
   *
   * \param[in] milliseconds_per_step The time of a step, its own 100 ms where
   *                                  left out; 0 for a step at each
   *                                  Player::Update() but the first.
   */
  explicit PulsingCube(uint16_t milliseconds_per_step =
                           internal::PulsingCubeSettings::kMillisecondsPerStep);

  /*!
   * \brief Grows or shrinks the cube by a voxel on each side; once done, it
   *        stays at the center.
   */
  void Step();

  /*!
   * \brief Draws the cube on `frame`, which it darkens first.
   *
   * \param[in,out] frame The frame to draw on.
   */
  void Draw(Frame& frame) const;

  /*! \brief Returns whether it has grown and shrunk back to the center. */
  bool IsDone() const { return done_; }

  /*! \brief Returns the time of a step, as it was made with. */
  uint16_t GetMillisecondsPerStep() const { return milliseconds_per_step_; }

 private:
  internal::BackAndForth bounce_{internal::PulsingCubeSettings::kMostGrown};
  bool done_{false};
  uint16_t milliseconds_per_step_;
};

}  // namespace ledcube

#endif  // LEDCUBE_SRC_LEDCUBE_EFFECT_PULSINGCUBE_H_
