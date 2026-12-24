// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/effect/TwistedPlane.h"

#include <stdint.h>

#include "ledcube/Frame.h"
#include "ledcube/effect/circle.h"

namespace ledcube {
namespace {

using Settings = internal::TwistedPlaneSettings;

}  // namespace

TwistedPlane::TwistedPlane(uint16_t milliseconds_per_step)
    : milliseconds_per_step_{milliseconds_per_step} {}

void TwistedPlane::Step() {
  angle_ = static_cast<uint8_t>(angle_ + Settings::kAnglePerStep);
}

void TwistedPlane::Draw(Frame& frame) const {
  frame.ClearVoxels();
  for (uint_fast8_t z{0u}; z < kLedsPerSide; z++) {
    auto const twist{static_cast<uint8_t>(z * Settings::kAnglePerLayer)};
    auto const angle{static_cast<uint8_t>(angle_ + twist)};
    internal::DrawDiameter(frame, angle, static_cast<uint8_t>(z));
  }
}

}  // namespace ledcube
