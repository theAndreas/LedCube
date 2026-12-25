// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/effect/WiringCheck.h"

#include <Utl.h>
#include <stdint.h>
#include <utl/attributes.h>

#include "ledcube/Frame.h"

namespace ledcube {
namespace {

using Settings = internal::WiringCheckSettings;

constexpr uint8_t kPlanes{3u * kLedsPerSide};
constexpr uint8_t kColumns{kLedsPerSide * kLedsPerSide};
constexpr uint16_t kVoxels{static_cast<uint16_t>(kColumns) * kLedsPerSide};

// The voxel at `position` of the cube, counted along x, then y, then z.
Voxel VoxelAt(uint16_t position) {
  auto const column{static_cast<uint8_t>(position % kColumns)};
  return Voxel{static_cast<uint8_t>(column % kLedsPerSide),
               static_cast<uint8_t>(column / kLedsPerSide),
               static_cast<uint8_t>(position / kColumns)};
}

// Lights the plane at `position` of those across x, then y, then z.
void DrawPlane(Frame& frame, uint8_t position) {
  auto const axis{static_cast<Axis>(position / kLedsPerSide)};
  auto const index{static_cast<uint8_t>(position % kLedsPerSide)};
  // Cannot fail: the axis is named and the plane lies within the cube.
  utl::Discard(frame.SetPlane(Plane{axis, index}));
}

void DrawColumn(Frame& frame, uint16_t position) {
  Voxel const foot{VoxelAt(position)};
  frame.SetVoxelsZ(foot.x, foot.y, internal::kRowLit);
}

void DrawVoxel(Frame& frame, uint16_t position) {
  Voxel const voxel{VoxelAt(position)};
  frame.SetVoxel(voxel.x, voxel.y, voxel.z);
}

// Lights the x axis from the origin to `last`.
void DrawXAxis(Frame& frame, uint8_t last) {
  for (uint_fast8_t x{0u}; x <= last; x++) {
    frame.SetVoxel(static_cast<uint8_t>(x), 0u, 0u);
  }
}

}  // namespace

WiringCheck::WiringCheck(uint16_t milliseconds_per_step)
    : milliseconds_per_step_{milliseconds_per_step} {}

void WiringCheck::Step() {
  // Each phase named, no default, so that the compiler reports one added
  // (T-15).
  switch (phase_) {  // GCOVR_EXCL_BR_LINE: none but a named phase
    case Phase::kPlanes:
      StepThrough(Run{kPlanes, Settings::kStepsPerPlane}, Phase::kColumns);
      break;
    case Phase::kColumns:
      StepThrough(Run{kColumns, Settings::kStepsPerColumn}, Phase::kVoxels);
      break;
    case Phase::kVoxels:
      StepThrough(Run{kVoxels, Settings::kStepsPerVoxel}, Phase::kXAxis);
      break;
    case Phase::kXAxis:
      StepThrough(Run{kLedsPerSide, Settings::kStepsPerAxisVoxel},
                  Phase::kDone);
      break;
    case Phase::kDone:
      break;  // The x axis stays lit
  }
}

void WiringCheck::Draw(Frame& frame) const {
  frame.ClearVoxels();
  switch (phase_) {  // GCOVR_EXCL_BR_LINE: none but a named phase
    case Phase::kPlanes:
      DrawPlane(frame, static_cast<uint8_t>(position_));
      break;
    case Phase::kColumns:
      DrawColumn(frame, position_);
      break;
    case Phase::kVoxels:
      DrawVoxel(frame, position_);
      break;
    case Phase::kXAxis:
      DrawXAxis(frame, static_cast<uint8_t>(position_));
      break;
    case Phase::kDone:
      DrawXAxis(frame, kLastCoordinate);
      break;
  }
}

void WiringCheck::StepThrough(Run run, Phase next) {
  held_ = static_cast<uint8_t>(held_ + 1u);
  if (held_ == run.steps_each) {
    held_ = 0u;
    position_ = static_cast<uint16_t>(position_ + 1u);
    if (position_ == run.count) {
      Enter(next);
    }
  }
}

void WiringCheck::Enter(Phase phase) {
  phase_ = phase;
  position_ = 0u;
}

}  // namespace ledcube
