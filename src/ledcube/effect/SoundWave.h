// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

/*!
 * \file
 * \brief SoundWave, a wall that spreads from an upright edge of the cube as a
 *        quarter circle.
 */

#ifndef LEDCUBE_SRC_LEDCUBE_EFFECT_SOUNDWAVE_H_
#define LEDCUBE_SRC_LEDCUBE_EFFECT_SOUNDWAVE_H_

#include <stdint.h>

#include "ledcube/Frame.h"

namespace ledcube {

/*! \cond */
namespace internal {

/*
 * A wave: the upright edge it spreads from, x at 0 or 7 by bit 0 and y at 0
 * or 7 by bit 1; the height of its wall, 1 to 8 layers from the bottom up;
 * and its radius, the distance from the edge of the voxels it lights, 0 to
 * 10.
 */
struct Wave {
  uint8_t edge;
  uint8_t height;
  uint8_t radius;
};

// A wave anew at radius 0, at an edge of chance with a wall of a height of
// chance; its chance from the generator SeedEffects() seeds.
Wave NewWave();

// `wave` a step later: a voxel wider, or anew once its arc has passed the
// opposite edge.
Wave Spread(Wave wave);

/*
 * Draws the arc of `wave` on `frame`: the voxels of its wall whose distance
 * to its edge rounds to its radius, so that the arcs of the radii one after
 * another light each column once.
 */
void DrawWave(Wave wave, Frame& frame);

/*
 * The configuration of SoundWave: a value is changed here, and the class's
 * block and docs/effects.md with it.
 */
struct SoundWaveSettings {
  static constexpr uint16_t kMillisecondsPerStep{60u};
};

}  // namespace internal
/*! \endcond */

/*!
 * \brief SoundWave: a wall that spreads from an upright edge of the cube as a
 *        quarter circle to the opposite edge, then the next, on and on.
 *
 * A wave starts at an edge of chance as a wall of 1 to 8 layers from the
 * bottom up, a height of chance, and widens a voxel each 60 ms, the arc of
 * the voxels as far from the edge, until it has passed the opposite edge
 * after 11 steps; the next starts at once. It draws its chance from the
 * generator that SeedEffects() seeds. An animation for a Player. 6 bytes of
 * RAM.
 */
class SoundWave {
 public:
  /*!
   * \brief Makes the effect, which steps each `milliseconds_per_step`.
   *
   * \param[in] milliseconds_per_step The time of a step, its own 60 ms where
   *                                  left out; 0 for a step at each
   *                                  Player::Update() but the first.
   */
  explicit SoundWave(uint16_t milliseconds_per_step =
                         internal::SoundWaveSettings::kMillisecondsPerStep);

  /*!
   * \brief Widens the wave a voxel, or starts the next once it has passed the
   *        opposite edge; at the first step, starts the first, so that an
   *        effect that holds it is made when compiling (M-5).
   */
  void Step();

  /*!
   * \brief Draws the wave on `frame`, which it darkens first.
   *
   * \param[in,out] frame The frame to draw on.
   */
  void Draw(Frame& frame) const;

  /*! \brief Returns false: the waves follow each other on and on. */
  static constexpr bool IsDone() { return false; }

  /*! \brief Returns the time of a step, as it was made with. */
  uint16_t GetMillisecondsPerStep() const { return milliseconds_per_step_; }

 private:
  internal::Wave wave_{};
  // Whether the first step has started the first wave.
  bool started_{false};
  uint16_t milliseconds_per_step_;
};

}  // namespace ledcube

#endif  // LEDCUBE_SRC_LEDCUBE_EFFECT_SOUNDWAVE_H_
