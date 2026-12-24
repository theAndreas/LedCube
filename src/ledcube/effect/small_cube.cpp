// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/effect/small_cube.h"

#include <stdint.h>

#include "ledcube/Frame.h"
#include "ledcube/graphics/draw.h"

namespace ledcube {
namespace internal {

void DrawSmallCube(Frame& frame, Voxel corner) {
  Voxel const opposite{static_cast<uint8_t>(corner.x + 1u),
                       static_cast<uint8_t>(corner.y + 1u),
                       static_cast<uint8_t>(corner.z + 1u)};
  // Cannot fail: both corners lie within the cube, and the style is named.
  DrawBox(frame, corner, opposite, BoxStyle::kFilled);
}

}  // namespace internal
}  // namespace ledcube
