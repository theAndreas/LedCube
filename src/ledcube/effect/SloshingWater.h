// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

/*!
 * \file
 * \brief SloshingWater, a cube half full of water that is tilted.
 */

#ifndef LEDCUBE_SRC_LEDCUBE_EFFECT_SLOSHINGWATER_H_
#define LEDCUBE_SRC_LEDCUBE_EFFECT_SLOSHINGWATER_H_

#include <stdint.h>

#include "ledcube/Frame.h"
#include "ledcube/effect/WaterSurface.h"

namespace ledcube {

/*! \cond */
namespace internal {

/*
 * The configuration of SloshingWater: a value is changed here, and the class's
 * block and docs/effects.md with it. A static_assert checks the bound of each
 * value that has one, beside it, or in the source file where the bound needs
 * the constants of that file.
 */
struct SloshingWaterSettings {
  static constexpr uint16_t kMillisecondsPerStep{40u};
  // The steps from a tilt to the next.
  static constexpr uint8_t kStepsPerTilt{75u};
  static_assert(kStepsPerTilt > 0u, "a tilt after the other");
  // How steep the water at rest is once the cube is tilted: 128ths of a voxel
  // each half voxel from the middle.
  static constexpr int8_t kSteepness{28};
  // How much of it the tilt changes by in a step, along each axis.
  static constexpr int8_t kTiltPerStep{4};
  static_assert(kTiltPerStep > 0, "a cube that tilts");
};

// How steep the water at rest lies along x and y, as kSteepness counts.
struct Tilt {
  int8_t x;
  int8_t y;
};

// Tilts the cube from `from` to `to` under `water`, whose columns stay as high
// as they are, and so are as much further from where they come to rest.
void TiltUnder(Water& water, Tilt from, Tilt to);

}  // namespace internal
/*! \endcond */

/*!
 * \brief A cube half full of water that is tilted now to one side, now to
 *        another, so that the water sloshes.
 *
 * Each 3 s the cube seems to be tilted to another side of chance, at least a
 * quarter turn from the one before. The water runs there, climbs the wall,
 * comes back and swings until it lies level again: slanted, as the cube itself
 * stands still. The wave equation of WaterSurface moves it. A step each 40 ms.
 * Its chance is from the generator that SeedEffects() seeds. An animation for a
 * Player. 262 bytes of RAM, 256 of them the water, and 128 of the stack while
 * it steps. In flash Sine() with its table of 65 bytes, unless the sketch has
 * it.
 */
class SloshingWater {
 public:
  /*!
   * \brief Makes the effect, which steps each `milliseconds_per_step`.
   *
   * \param[in] milliseconds_per_step The time of a step, its own 40 ms where
   *                                  left out; 0 for a step at each
   *                                  Player::Update() but the first.
   */
  explicit SloshingWater(
      uint16_t milliseconds_per_step =
          internal::SloshingWaterSettings::kMillisecondsPerStep);

  /*!
   * \brief Moves the water on by a step, and tilts the cube on; every 75 steps,
   *        from the first on, draws another side to tilt it to.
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
  // The height of each column above where it comes to rest as the cube is
  // tilted now, not above its layer: so tilted water moves as level water does.
  internal::Water water_{};
  internal::Tilt tilt_{};
  // The side it tilts to, as an angle about the central axis.
  uint8_t side_{0u};
  // The steps until the next tilt.
  uint8_t waiting_{0u};
  uint16_t milliseconds_per_step_;
};

}  // namespace ledcube

#endif  // LEDCUBE_SRC_LEDCUBE_EFFECT_SLOSHINGWATER_H_
