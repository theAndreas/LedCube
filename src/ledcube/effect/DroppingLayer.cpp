// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/effect/DroppingLayer.h"

#include <stdint.h>

#include "ledcube/Frame.h"
#include "ledcube/effect/edge.h"
#include "ledcube/effect/progress.h"

namespace ledcube {
namespace {

// The rings within the outermost.
constexpr uint8_t kInnerRings{3u};

}  // namespace

DroppingLayer::DroppingLayer(uint16_t milliseconds_per_step)
    : milliseconds_per_step_{milliseconds_per_step} {}

void DroppingLayer::Step() {
  if (!IsDone()) {
    step_++;
  }
}

void DroppingLayer::Draw(Frame& frame) const {
  frame.ClearVoxels();
  for (uint_fast8_t y{0u}; y < kLedsPerSide; y++) {
    for (uint_fast8_t x{0u}; x < kLedsPerSide; x++) {
      Voxel const column{static_cast<uint8_t>(x), static_cast<uint8_t>(y), 0u};
      frame.SetVoxel(column.x, column.y, LayerOf(column));
    }
  }
}

uint8_t DroppingLayer::LayerOf(Voxel column) const {
  if (step_ < kDropSteps) {
    auto const wait{static_cast<uint8_t>(column.y * Settings::kStepsBetween)};
    uint8_t const fallen{
        internal::StepsInto(step_, internal::Movement{wait, kLastCoordinate})};
    return static_cast<uint8_t>(kLastCoordinate - fallen);
  }
  auto const from_the_middle{
      static_cast<uint8_t>(kInnerRings - internal::VoxelsToTheEdge(column))};
  auto const wait{
      static_cast<uint8_t>(from_the_middle * Settings::kStepsBetween)};
  return internal::StepsInto(static_cast<uint8_t>(step_ - kDropSteps),
                             internal::Movement{wait, kLastCoordinate});
}

}  // namespace ledcube
