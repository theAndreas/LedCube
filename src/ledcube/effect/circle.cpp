// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/effect/circle.h"

#include <stdint.h>

#include "ledcube/Frame.h"
#include "ledcube/math/sine.h"

namespace ledcube {
namespace internal {

Voxel OnTheCircle(uint8_t angle, uint8_t z) {
  return Voxel{ToCoordinate(Cosine(angle)), ToCoordinate(Sine(angle)), z};
}

}  // namespace internal
}  // namespace ledcube
