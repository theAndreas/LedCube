// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later
/*!
 * \file
 * \brief LorenzAttractor, a point on the Lorenz attractor, with a trail.
 */

#ifndef LEDCUBE_SRC_LEDCUBE_EFFECT_LORENZATTRACTOR_H_
#define LEDCUBE_SRC_LEDCUBE_EFFECT_LORENZATTRACTOR_H_

#include <Utl.h>
#include <stdint.h>
#include <utl/array.h>

#include "ledcube/Frame.h"

namespace ledcube {

/*! \cond */
namespace internal {

/*
 * The configuration of LorenzAttractor: a value is changed here, and the
 * class's block and docs/effects.md with it. A static_assert checks the bound
 * of each value that has one, beside it, or in the source file where the bound
 * needs the constants of that file.
 */
struct LorenzAttractorSettings {
  static constexpr uint16_t kMillisecondsPerStep{30u};
  // The point and those of its trail, a step apart each.
  static constexpr uint8_t kPoints{48u};
  static_assert(kPoints > 0u, "a point to be seen");
};

// The parts of a unit in which a LorenzState counts.
constexpr int32_t kLorenzParts{1024};

// Where the point is, by the names of Lorenz's equations.
struct LorenzState {
  int32_t x;
  int32_t y;
  int32_t z;
};

// `state` a 64th of a unit of time later.
LorenzState Flowed(LorenzState const& state);

// The voxel that shows `state`: x from left to right, z upward and y in depth;
// one beyond the cube at its wall.
Voxel ToVoxel(LorenzState const& state);

// On a wide way round, so that the trail is long from the start.
constexpr LorenzState kLorenzStart{11 * kLorenzParts, 18 * kLorenzParts,
                                   35 * kLorenzParts};

}  // namespace internal
/*! \endcond */

/*!
 * \brief A point that runs along the Lorenz attractor, with a trail behind it.
 *
 * It circles in one of two wings, further out each time, until it changes to
 * the other, now after a few rounds, now after many; seen from the front, the
 * wings lie left and right. The equations are those of Lorenz, with 10, 28 and
 * 8/3, in fixed point. The trail is the 47 points before, some round of a wing.
 * A step each 30 ms. An animation for a Player. 160 bytes of RAM.
 */
class LorenzAttractor {
 public:
  /*!
   * \brief Makes the effect, which steps each `milliseconds_per_step`.
   *
   * \param[in] milliseconds_per_step The time of a step, its own 30 ms where
   *                                  left out; 0 for a step at each
   *                                  Player::Update() but the first.
   */
  explicit LorenzAttractor(
      uint16_t milliseconds_per_step =
          internal::LorenzAttractorSettings::kMillisecondsPerStep);

  /*!
   * \brief Moves the point on by a step.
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
  internal::LorenzState state_{internal::kLorenzStart};
  // The voxels of the point at its last steps, in a ring, and where in it the
  // next one goes.
  utl::array<Voxel, internal::LorenzAttractorSettings::kPoints> trail_{};
  uint8_t next_{0u};
  // The points of the trail there are, fewer at the start.
  uint8_t points_{0u};
  uint16_t milliseconds_per_step_;
};

}  // namespace ledcube

#endif  // LEDCUBE_SRC_LEDCUBE_EFFECT_LORENZATTRACTOR_H_
