// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/effect/Sparkle.h"

#include <stdint.h>

#include "ledcube/Frame.h"
#include "ledcube/effect/random.h"
#include "ledcube/graphics/VoxelOrder.h"

namespace ledcube {
namespace {

// The starts of a VoxelOrder, 1 to 511.
constexpr uint32_t kStarts{511u};

}  // namespace

Sparkle::Sparkle(uint16_t milliseconds_per_step)
    : milliseconds_per_step_{milliseconds_per_step} {}

void Sparkle::Step() {
  if (!done_) {
    done_ = more_.Step();
    start_ =
        static_cast<uint16_t>(1u + internal::EffectRandom().Below(kStarts));
  }
}

void Sparkle::Draw(Frame& frame) const {
  frame.ClearVoxels();
  if (start_ != 0u) {
    internal::VoxelOrder order{start_};
    for (uint_fast8_t lit{0u}; lit <= more_.position(); lit++) {
      Voxel const voxel{order.Next()};
      frame.SetVoxel(voxel.x, voxel.y, voxel.z);
    }
  }
}

}  // namespace ledcube
