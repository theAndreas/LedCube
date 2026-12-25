// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

/*!
 * \file
 * \brief Metaballs, three balls that flow into one another and part again.
 */

#ifndef LEDCUBE_SRC_LEDCUBE_EFFECT_METABALLS_H_
#define LEDCUBE_SRC_LEDCUBE_EFFECT_METABALLS_H_

#include <Utl.h>
#include <stdint.h>
#include <utl/array.h>

#include "ledcube/Frame.h"
#include "ledcube/graphics/point.h"

namespace ledcube {

/*! \cond */
namespace internal {

/*
 * The configuration of Metaballs: a value is changed here, and the class's
 * block and docs/effects.md with it. A static_assert checks the bound of each
 * value that has one, beside it, or in the source file where the bound needs
 * the constants of that file.
 */
struct MetaballsSettings {
  static constexpr uint16_t kMillisecondsPerStep{40u};
  // The part of a round they move on a step, in 256ths.
  static constexpr uint8_t kPhasePerStep{1u};
  // How far a ball's center swings from the middle of the cube, in quarters of
  // a voxel.
  static constexpr uint8_t kReach{11u};
  /*
   * How far the field of a ball reaches from its center, in quarters of a
   * voxel, and the field from which on a voxel is lit: the higher, the smaller
   * the balls, and the later they join.
   */
  static constexpr uint8_t kRange{14u};
  static constexpr uint8_t kThreshold{90u};
};

constexpr uint8_t kMetaballs{3u};

// The centers of the balls, in quarters of a voxel from 0.
using MetaballCenters = utl::array<Point, kMetaballs>;

/*
 * Draws the balls about `centers` on `frame`, whose voxels it writes all: lit
 * where the fields of the balls together reach the threshold.
 */
void DrawMetaballs(Frame& frame, MetaballCenters const& centers);

}  // namespace internal
/*! \endcond */

/*!
 * \brief Three balls that fly through the cube, flow into one another where
 *        they come close and part again.
 *
 * Each ball has a field that falls off with the distance to its center, and a
 * voxel is lit where the three together are strong enough: a neck grows
 * between two balls before they touch. A ball alone is 3 to 4 voxels wide.
 * They swing once, twice and three times along the axes, each ball in another
 * order, in a round of 10.24 s. An animation for a Player. 3 bytes of RAM. In
 * flash Sine() with its table of 65 bytes, unless the sketch has it.
 */
class Metaballs {
 public:
  /*!
   * \brief Makes the effect, which steps each `milliseconds_per_step`.
   *
   * \param[in] milliseconds_per_step The time of a step, its own 40 ms where
   *                                  left out; 0 for a step at each
   *                                  Player::Update() but the first.
   */
  explicit Metaballs(uint16_t milliseconds_per_step =
                         internal::MetaballsSettings::kMillisecondsPerStep);

  /*!
   * \brief Moves the balls on by a step.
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
  // The part of a round gone by, in 256ths.
  uint8_t phase_{0u};
  uint16_t milliseconds_per_step_;
};

}  // namespace ledcube

#endif  // LEDCUBE_SRC_LEDCUBE_EFFECT_METABALLS_H_
