// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/effect/Helix.h"

#include <stdint.h>

#include "ledcube/Frame.h"
#include "ledcube/effect/circle.h"
#include "ledcube/math/sine.h"

namespace ledcube {
namespace {

using Settings = internal::HelixSettings;

// Lights the voxel of layer `z` on the circle about the axis at `angle`.
void LightOnTheCircle(Frame& frame, uint8_t angle, uint8_t z) {
  Voxel const voxel{internal::OnTheCircle(angle, z)};
  frame.SetVoxel(voxel.x, voxel.y, voxel.z);
}

}  // namespace

Helix::Helix(uint16_t milliseconds_per_step)
    : milliseconds_per_step_{milliseconds_per_step} {}

void Helix::Step() {
  phase_ = static_cast<uint8_t>(phase_ + Settings::kAnglePerStep);
}

void Helix::Draw(Frame& frame) const {
  frame.ClearVoxels();
  for (uint_fast8_t z{0u}; z < kLedsPerSide; z++) {
    auto const layer{static_cast<uint8_t>(z)};
    auto const angle{
        static_cast<uint8_t>(phase_ + (layer * Settings::kAnglePerLayer))};
    LightOnTheCircle(frame, angle, layer);
    LightOnTheCircle(frame, static_cast<uint8_t>(angle + kHalfTurn), layer);
  }
}

}  // namespace ledcube
