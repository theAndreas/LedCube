// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/effect/HilbertCurve.h"

#include <stdint.h>

#include "ledcube/Frame.h"
#include "ledcube/graphics/hilbert.h"

namespace ledcube {

HilbertCurve::HilbertCurve(uint16_t milliseconds_per_step)
    : milliseconds_per_step_{milliseconds_per_step} {}

void HilbertCurve::Step() {
  if (!IsDone()) {
    step_++;
  }
}

void HilbertCurve::Draw(Frame& frame) const {
  frame.ClearVoxels();
  bool const filling{step_ <= kStepsToFill};
  auto const moved{static_cast<uint16_t>(step_ * Settings::kVoxelsPerStep)};
  uint16_t const tail{filling ? uint16_t{0u}
                              : static_cast<uint16_t>(moved - kVoxels)};
  uint16_t const head{filling ? moved : kVoxels};
  for (uint16_t index{tail}; index < head; index++) {
    Voxel const voxel{internal::VoxelOnHilbertCurve(index)};
    frame.SetVoxel(voxel.x, voxel.y, voxel.z);
  }
}

}  // namespace ledcube
