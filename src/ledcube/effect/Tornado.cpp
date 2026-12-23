// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/effect/Tornado.h"

#include <stdint.h>

#include "ledcube/Frame.h"
#include "ledcube/math/sine.h"

namespace ledcube {
namespace {

using Settings = internal::TornadoSettings;

// The strands evenly apart about the turn, of 2 * kHalfTurn.
constexpr uint8_t kAngleBetweenStrands{
    static_cast<uint8_t>((2u * kHalfTurn) / Settings::kStrands)};

// Lights the voxel of layer `z` at `angle` on the circle of a diameter of `z`.
void LightOnTheFunnel(Frame& frame, uint8_t angle, uint8_t z) {
  uint8_t const x{ToCoordinateOnACircle(Cosine(angle), z)};
  uint8_t const y{ToCoordinateOnACircle(Sine(angle), z)};
  frame.SetVoxel(x, y, z);
}

}  // namespace

Tornado::Tornado(uint16_t milliseconds_per_step)
    : milliseconds_per_step_{milliseconds_per_step} {}

void Tornado::Step() {
  phase_ = static_cast<uint8_t>(phase_ + Settings::kAnglePerStep);
}

void Tornado::Draw(Frame& frame) const {
  frame.ClearVoxels();
  for (uint_fast8_t z{0u}; z < kLedsPerSide; z++) {
    auto const layer{static_cast<uint8_t>(z)};
    auto const twist{static_cast<uint8_t>(layer * Settings::kAnglePerLayer)};
    for (uint_fast8_t strand{0u}; strand < Settings::kStrands; strand++) {
      auto const apart{static_cast<uint8_t>(strand * kAngleBetweenStrands)};
      auto const angle{static_cast<uint8_t>(phase_ + twist + apart)};
      LightOnTheFunnel(frame, angle, layer);
    }
  }
}

}  // namespace ledcube
