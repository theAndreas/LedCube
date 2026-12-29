// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/effect/Percolation.h"

#include <stdint.h>

#include "ledcube/Frame.h"
#include "ledcube/effect/columns.h"
#include "ledcube/effect/progress.h"
#include "ledcube/effect/random.h"
#include "ledcube/effect/way.h"
#include "ledcube/graphics/transform.h"

namespace ledcube {
namespace {

using Settings = internal::PercolationSettings;

// The step it is through is the first of those it stands.
constexpr uint8_t kSinks{Settings::kStandSteps - 1u};
constexpr uint8_t kEnds{kSinks + (kLedsPerSide * Settings::kSinkSteps)};

// Whether the water in `water` comes to `voxel`: from above the cube, or from a
// voxel beside it.
bool ComesTo(Frame const& water, Voxel voxel) {
  return (voxel.z == kLastCoordinate) ||
         (internal::LitBeside(water, voxel) > 0u);
}

// Whether an open voxel glimmers at `step`: one plane aslant after another.
bool Glimmers(Voxel voxel, uint8_t step) {
  auto const plane{static_cast<uint8_t>(voxel.x + voxel.y + voxel.z + step)};
  return (plane % Settings::kGlimmersOneIn) == 0u;
}

// Whether water is on the floor of `water`.
bool IsOnTheFloor(Frame const& water) {
  for (uint8_t y{0u}; y < kLedsPerSide; y++) {
    if (water.GetVoxelsX(y, 0u) != 0u) {
      return true;
    }
  }
  return false;
}

}  // namespace

Percolation::Percolation(uint16_t milliseconds_per_step)
    : milliseconds_per_step_{milliseconds_per_step} {}

void Percolation::Step() {
  step_++;
  if (through_ == 0u) {
    Open();
    Flow();
    through_ = IsOnTheFloor(water_) ? uint8_t{1u} : uint8_t{0u};
    return;
  }
  through_++;
  uint8_t const sinking{internal::StepsSinceStartOf(
      internal::Movement{kSinks, kEnds - kSinks}, through_)};
  bool const sinks{(sinking > 0u) && ((sinking % Settings::kSinkSteps) == 0u)};
  if (sinks) {
    ShiftDownward(water_);
  }
  if (through_ == kEnds) {
    through_ = 0u;
    open_.ClearVoxels();
  }
}

void Percolation::Draw(Frame& frame) const {
  frame = water_;
  if (through_ > 0u) {
    return;
  }
  for (uint8_t z{0u}; z < kLedsPerSide; z++) {
    internal::ForEachColumn([this, &frame, z](Voxel column) {
      Voxel const voxel{column.x, column.y, z};
      bool const is_open{open_.GetVoxel(voxel.x, voxel.y, z) != 0u};
      if (is_open && Glimmers(voxel, step_)) {
        frame.SetVoxel(voxel.x, voxel.y, z);
      }
    });
  }
}

void Percolation::Flow() {
  // From the floor up, so that water does not fall through a column in a step.
  for (uint8_t z{0u}; z < kLedsPerSide; z++) {
    internal::ForEachColumn([this, z](Voxel column) {
      Voxel const voxel{column.x, column.y, z};
      bool const is_open{open_.GetVoxel(voxel.x, voxel.y, z) != 0u};
      if (is_open && ComesTo(water_, voxel)) {
        water_.SetVoxel(voxel.x, voxel.y, z);
      }
    });
  }
}

void Percolation::Open() {
  for (uint_fast8_t i{0u}; i < Settings::kOpenedPerStep; i++) {
    uint8_t const x{internal::DrawnBelow(kLedsPerSide)};
    uint8_t const y{internal::DrawnBelow(kLedsPerSide)};
    uint8_t const z{internal::DrawnBelow(kLedsPerSide)};
    open_.SetVoxel(x, y, z);
  }
}

}  // namespace ledcube
