// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/effect/LissajousTrail.h"

#include <stdint.h>

#include "ledcube/Frame.h"
#include "ledcube/math/sine.h"

namespace ledcube {
namespace {

using Settings = internal::LissajousTrailSettings;

// The times the point swings along each axis in a round.
constexpr uint8_t kSwingsAlongX{3u};
constexpr uint8_t kSwingsAlongY{4u};
constexpr uint8_t kSwingsAlongZ{5u};

// The coordinate at `phase` of the round along an axis it swings `swings`
// times along; the product wraps around with the swing.
uint8_t SwungTo(uint8_t phase, uint8_t swings) {
  return ToCoordinate(Sine(static_cast<uint8_t>(phase * swings)));
}

}  // namespace

LissajousTrail::LissajousTrail(uint16_t milliseconds_per_step)
    : milliseconds_per_step_{milliseconds_per_step} {}

void LissajousTrail::Step() {
  phase_ = static_cast<uint8_t>(phase_ + Settings::kPhasePerStep);
}

void LissajousTrail::Draw(Frame& frame) const {
  frame.ClearVoxels();
  for (uint_fast8_t point{0u}; point < Settings::kPoints; point++) {
    auto const behind{static_cast<uint8_t>(point * Settings::kPhasePerStep)};
    auto const phase{static_cast<uint8_t>(phase_ - behind)};
    frame.SetVoxel(SwungTo(phase, kSwingsAlongX), SwungTo(phase, kSwingsAlongY),
                   SwungTo(phase, kSwingsAlongZ));
  }
}

}  // namespace ledcube
