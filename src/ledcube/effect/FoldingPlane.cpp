// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/effect/FoldingPlane.h"

#include <stdint.h>

#include "ledcube/Frame.h"
#include "ledcube/graphics/draw.h"
#include "ledcube/math/sine.h"

namespace ledcube {
namespace {

// The upper end of the door, or its hinge, in a layer.
struct Place {
  uint8_t x;
  uint8_t y;
};

// `wave`, 0 to 127, over the width of the door, rounded: 0 to 7.
uint8_t AcrossTheDoor(int8_t wave) {
  auto const scaled{(kLastCoordinate * wave) + (internal::kWavePeak / 2)};
  return static_cast<uint8_t>(scaled / internal::kWavePeak);
}

// `place` a quarter turn on about the central axis, from the edge at 0, 0 to
// that at 0, 7.
Place TurnedAQuarter(Place place) {
  return Place{place.y, static_cast<uint8_t>(kLastCoordinate - place.x)};
}

}  // namespace

FoldingPlane::FoldingPlane(uint16_t milliseconds_per_step)
    : milliseconds_per_step_{milliseconds_per_step} {}

void FoldingPlane::Step() {
  if (!IsDone()) {
    step_++;
  }
}

void FoldingPlane::Draw(Frame& frame) const {
  frame.ClearVoxels();
  auto const fold{static_cast<uint8_t>(step_ / Settings::kStepsPerFold)};
  auto const in_fold{static_cast<uint8_t>(step_ % Settings::kStepsPerFold)};
  auto const angle{
      static_cast<uint8_t>(in_fold * (kQuarterTurn / Settings::kStepsPerFold))};
  Place hinge{0u, 0u};
  Place end{AcrossTheDoor(Cosine(angle)), AcrossTheDoor(Sine(angle))};
  for (uint_fast8_t turned{0u}; turned < fold; turned++) {
    hinge = TurnedAQuarter(hinge);
    end = TurnedAQuarter(end);
  }
  for (uint_fast8_t z{0u}; z < kLedsPerSide; z++) {
    auto const layer{static_cast<uint8_t>(z)};
    // Cannot fail: both ends lie within the cube.
    DrawLine(frame, Voxel{hinge.x, hinge.y, layer}, Voxel{end.x, end.y, layer});
  }
}

}  // namespace ledcube
