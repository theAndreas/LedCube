// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

/*!
 * \file
 * \brief Wanderer, a point that wanders through the cube by chance.
 */

#ifndef LEDCUBE_SRC_LEDCUBE_EFFECT_WANDERER_H_
#define LEDCUBE_SRC_LEDCUBE_EFFECT_WANDERER_H_

#include <stdint.h>

#include "ledcube/Frame.h"
#include "ledcube/graphics/point.h"

namespace ledcube {
namespace internal {

/*
 * A point that moves a voxel a step along an axis, and at one step in four
 * along an axis and in a direction of chance; at a wall it turns back. Its
 * chance is that of the effects. 5 bytes of RAM.
 */
class Wanderer {
 public:
  // Starts in the corner at 0, 0, 0, for an array of them.
  constexpr Wanderer() = default;

  // Starts at `start`, on its way up along x. Pre: `start` lies within the
  // cube.
  explicit constexpr Wanderer(Voxel start) : place_{PointOf(start)} {}

  // Moves the point a voxel on, between 0 and `last` along each axis. Pre:
  // `last` is 1 to 7, and the point lies within 0 to `last`.
  void Step(uint8_t last);

  // Returns where the point is.
  Voxel place() const;

 private:
  Point place_{};
  // The index of the axis it moves along, as Axis numbers them.
  uint8_t axis_{0u};
  bool upward_{true};
};

}  // namespace internal
}  // namespace ledcube

#endif  // LEDCUBE_SRC_LEDCUBE_EFFECT_WANDERER_H_
