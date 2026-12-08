// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/effect/Helix.h"

#include <stdint.h>

#include "ledcube/Frame.h"
#include "ledcube/effect/circle.h"
#include "ledcube/math/sine.h"

namespace ledcube {
namespace {

constexpr uint8_t kAnglePerStep{4u};
// A turn over the cube's 8 layers.
constexpr uint8_t kAnglePerLayer{32u};

// Lights the voxel of layer `z` on the circle about the axis at `angle`.
void LightOnTheCircle(Frame& frame, uint8_t angle, uint8_t z) {
  Voxel const voxel{internal::OnTheCircle(angle, z)};
  frame.SetVoxelFast(voxel.x, voxel.y, voxel.z);
}

}  // namespace

void Helix::Step() { phase_ = static_cast<uint8_t>(phase_ + kAnglePerStep); }

void Helix::Draw(Frame& frame) const {
  frame.ClearVoxels();
  for (uint_fast8_t z{0u}; z < kLedsPerSide; z++) {
    auto const layer{static_cast<uint8_t>(z)};
    auto const angle{static_cast<uint8_t>(phase_ + (layer * kAnglePerLayer))};
    LightOnTheCircle(frame, angle, layer);
    LightOnTheCircle(frame, static_cast<uint8_t>(angle + kHalfTurn), layer);
  }
}

}  // namespace ledcube
