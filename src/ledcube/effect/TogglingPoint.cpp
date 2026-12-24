// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/effect/TogglingPoint.h"

#include <stdint.h>

#include "ledcube/Frame.h"
#include "ledcube/effect/Wanderer.h"

namespace ledcube {

TogglingPoint::TogglingPoint(uint16_t milliseconds_per_step)
    : milliseconds_per_step_{milliseconds_per_step} {}

void TogglingPoint::Step() {
  point_.Step(kLastCoordinate);
  Voxel const place{point_.place()};
  bool const was_lit{lit_.GetVoxel(place.x, place.y, place.z) != 0u};
  lit_.WriteVoxel(place.x, place.y, place.z, !was_lit);
}

void TogglingPoint::Draw(Frame& frame) const {
  frame = lit_;
  Voxel const place{point_.place()};
  frame.SetVoxel(place.x, place.y, place.z);
}

}  // namespace ledcube
