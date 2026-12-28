// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

/*!
 * \file
 * \brief Trail, the last places of a point, for the effects whose point draws a
 *        trail that no formula gives.
 */

#ifndef LEDCUBE_SRC_LEDCUBE_EFFECT_TRAIL_H_
#define LEDCUBE_SRC_LEDCUBE_EFFECT_TRAIL_H_

#include <Utl.h>
#include <stdint.h>
#include <utl/array.h>

#include "ledcube/Frame.h"

namespace ledcube {
namespace internal {

/*
 * The last `Points` voxels a point was at, in a ring; empty at first. 3 bytes
 * of RAM a voxel, and 2.
 */
template <uint8_t Points>
class Trail {
 public:
  static_assert(Points > 0u, "a point to be seen");

  // Adds `point`, for the oldest one once there are `Points`. Pre: it lies
  // within the cube.
  void Add(Voxel point) {
    voxels_[next_] = point;
    next_ = static_cast<uint8_t>((next_ + 1u) % Points);
    if (points_ < Points) {
      points_++;
    }
  }

  // Lights each of the voxels on `frame`.
  void Draw(Frame& frame) const {
    // Until the ring is full, its points are its first ones.
    for (uint_fast8_t i{0u}; i < points_; i++) {
      Voxel const point{voxels_[i]};
      frame.SetVoxel(point.x, point.y, point.z);
    }
  }

 private:
  utl::array<Voxel, Points> voxels_{};
  // Where in the ring the next one goes.
  uint8_t next_{0u};
  // The voxels there are, fewer at the start.
  uint8_t points_{0u};
};

}  // namespace internal
}  // namespace ledcube

#endif  // LEDCUBE_SRC_LEDCUBE_EFFECT_TRAIL_H_
