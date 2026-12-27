// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

/*!
 * \file
 * \brief The six ways from a voxel to the ones beside it, for the effects whose
 *        things move or grow a voxel at a time.
 */

#ifndef LEDCUBE_SRC_LEDCUBE_EFFECT_WAY_H_
#define LEDCUBE_SRC_LEDCUBE_EFFECT_WAY_H_

#include <stdint.h>

#include "ledcube/Frame.h"
#include "ledcube/graphics/point.h"

namespace ledcube {
namespace internal {

constexpr uint8_t kWaysPerAxis{2u};
// The ways, 0 to 5: up and down along x, then along y, then along z.
constexpr uint8_t kWays{kAxes * kWaysPerAxis};

// The voxel next to `from` on `way`, 0 to 5. Beyond the cube a coordinate is
// above 7, below 0 as well, as it wraps around.
Voxel NextOn(uint8_t way, Voxel from);

// The first way, tried from `first` on, that leads from `from` to a voxel
// `is_free(voxel)` holds for, or kWays where none does. Pre: `first` is 0 to 5.
template <typename IsFree>
uint8_t FirstFreeWay(uint8_t first, Voxel from, IsFree is_free) {
  for (uint_fast8_t i{0u}; i < kWays; i++) {
    auto const way{static_cast<uint8_t>((first + i) % kWays)};
    if (is_free(NextOn(way, from))) {
      return way;
    }
  }
  return kWays;
}

// The lit voxels of `frame` among the six beside `voxel`. Pre: `voxel` lies
// within the cube.
uint8_t LitBeside(Frame const& frame, Voxel voxel);

}  // namespace internal
}  // namespace ledcube

#endif  // LEDCUBE_SRC_LEDCUBE_EFFECT_WAY_H_
