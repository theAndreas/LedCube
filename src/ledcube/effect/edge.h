// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

/*!
 * \file
 * \brief VoxelsToTheEdge(), how far a column lies within the cube.
 */

#ifndef LEDCUBE_SRC_LEDCUBE_EFFECT_EDGE_H_
#define LEDCUBE_SRC_LEDCUBE_EFFECT_EDGE_H_

#include <Utl.h>
#include <stdint.h>
#include <utl/min_max.h>

#include "ledcube/Frame.h"

namespace ledcube {
namespace internal {

// The voxels between `coordinate` and the nearer end of its axis: 0 to 3.
constexpr uint8_t VoxelsToTheEnd(uint8_t coordinate) {
  return utl::Min(coordinate,
                  static_cast<uint8_t>(kLastCoordinate - coordinate));
}

// The voxels between the column at the x and y of `column` and the nearest
// side face: 0 on a face, 3 for the four about the axis. Its z is not read.
constexpr uint8_t VoxelsToTheEdge(Voxel column) {
  return utl::Min(VoxelsToTheEnd(column.x), VoxelsToTheEnd(column.y));
}

}  // namespace internal
}  // namespace ledcube

#endif  // LEDCUBE_SRC_LEDCUBE_EFFECT_EDGE_H_
