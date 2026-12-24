// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/effect/FillingPlanes.h"

#include <stdint.h>

#include "ledcube/Frame.h"

namespace ledcube {
namespace {

// The axes in the order they are filled along.
Axis AxisOf(uint8_t turn) {
  Axis axis{Axis::kY};
  if (turn == 0u) {
    axis = Axis::kZ;
  } else if (turn == 1u) {
    axis = Axis::kX;
  } else {
    // Along y last.
  }
  return axis;
}

}  // namespace

FillingPlanes::FillingPlanes(uint16_t milliseconds_per_step)
    : milliseconds_per_step_{milliseconds_per_step} {}

void FillingPlanes::Step() {
  if (!IsDone()) {
    step_++;
  }
}

void FillingPlanes::Draw(Frame& frame) const {
  frame.ClearVoxels();
  Axis const axis{AxisOf(static_cast<uint8_t>(step_ / kStepsPerAxis))};
  uint8_t const in_axis{static_cast<uint8_t>(step_ % kStepsPerAxis)};
  bool const filling{in_axis <= kLedsPerSide};
  auto const beyond_full{static_cast<uint8_t>(in_axis - kLedsPerSide)};
  uint8_t const first{filling ? uint8_t{0u} : beyond_full};
  auto const end{static_cast<uint8_t>(filling ? in_axis : kLedsPerSide)};
  for (uint_fast8_t index{first}; index < end; index++) {
    // Cannot fail: the axis is named and the plane lies within the cube.
    frame.SetPlane(Plane{axis, static_cast<uint8_t>(index)});
  }
}

}  // namespace ledcube
