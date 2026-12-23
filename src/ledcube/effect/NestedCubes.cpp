// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/effect/NestedCubes.h"

#include <stdint.h>

#include "ledcube/Frame.h"
#include "ledcube/graphics/draw.h"

namespace ledcube {
namespace {

using Settings = internal::NestedCubesSettings;

// The lower of the two coordinates about the center, 3; the upper is 4.
constexpr uint8_t kBelowCenter{(kLedsPerSide / 2u) - 1u};

}  // namespace

NestedCubes::NestedCubes(uint16_t milliseconds_per_step)
    : milliseconds_per_step_{milliseconds_per_step} {}

void NestedCubes::Step() {
  if (!IsDone()) {
    step_++;
  }
}

// Cube `cube`, 0 the innermost, is lit from step `cube` for Settings::kStepsLit
// steps.
void NestedCubes::Draw(Frame& frame) const {
  frame.ClearVoxels();
  for (uint_fast8_t cube{0u}; cube < kCubes; cube++) {
    bool const lit{(step_ >= cube) && (step_ < (cube + Settings::kStepsLit))};
    if (lit) {
      auto const low{static_cast<uint8_t>(kBelowCenter - cube)};
      auto const high{static_cast<uint8_t>(kBelowCenter + 1u + cube)};
      // Cannot fail: both corners lie within the cube, and the style is
      // named.
      DrawBox(frame, Voxel{low, low, low}, Voxel{high, high, high},
              BoxStyle::kEdges);
    }
  }
}

}  // namespace ledcube
