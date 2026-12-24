// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/effect/circle.h"

#include <stdint.h>

#include "ledcube/Frame.h"
#include "ledcube/graphics/draw.h"
#include "ledcube/math/sine.h"

namespace ledcube {
namespace internal {

Voxel OnTheCircle(uint8_t angle, uint8_t z) {
  return Voxel{ToCoordinate(Cosine(angle)), ToCoordinate(Sine(angle)), z};
}

void DrawDiameter(Frame& frame, uint8_t angle, uint8_t z) {
  auto const opposite{static_cast<uint8_t>(angle + kHalfTurn)};
  // Cannot fail: both ends lie within the cube.
  DrawLine(frame, OnTheCircle(angle, z), OnTheCircle(opposite, z));
}

}  // namespace internal
}  // namespace ledcube
