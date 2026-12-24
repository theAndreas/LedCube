// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/effect/WindingPlane.h"

#include <stdint.h>

#include "ledcube/Frame.h"
#include "ledcube/effect/circle.h"
#include "ledcube/effect/progress.h"

namespace ledcube {

WindingPlane::WindingPlane(uint16_t milliseconds_per_step)
    : milliseconds_per_step_{milliseconds_per_step} {}

void WindingPlane::Step() {
  if (!IsDone()) {
    step_++;
  }
}

void WindingPlane::Draw(Frame& frame) const {
  frame.ClearVoxels();
  auto const in_way{static_cast<uint8_t>(step_ % kStepsPerWay)};
  bool const back{step_ >= kStepsPerWay};
  for (uint_fast8_t z{0u}; z < kLedsPerSide; z++) {
    auto const start{static_cast<uint8_t>(z * Settings::kStepsBetweenLayers)};
    uint8_t const turned{internal::StepsInto(
        in_way, internal::Movement{start, uint8_t{kStepsPerTurn}})};
    // A whole turn is 0 again, as an angle is of 8 bits.
    auto const angle{static_cast<uint8_t>(turned * Settings::kAnglePerStep)};
    auto const there_or_back{
        static_cast<uint8_t>(back ? (uint8_t{0u} - angle) : angle)};
    internal::DrawDiameter(frame, there_or_back, static_cast<uint8_t>(z));
  }
}

}  // namespace ledcube
