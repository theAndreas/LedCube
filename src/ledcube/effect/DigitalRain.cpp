// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/effect/DigitalRain.h"

#include <stdint.h>

#include "ledcube/Frame.h"

namespace ledcube {
namespace {

// The voxels of a streak: its head and the two of its tail above it.
constexpr uint8_t kLength{3u};

}  // namespace

void DigitalRain::Step() { drops_.Step(); }

void DigitalRain::Draw(Frame& frame) const {
  frame.ClearVoxels();
  // The drop is the head, the tail above it.
  drops_.ForEachInCube([&frame](Voxel const& head) {
    for (uint_fast8_t i{0u}; i < kLength; i++) {
      auto const z{static_cast<uint8_t>(head.z + i)};
      if (z < kLedsPerSide) {
        frame.SetVoxelFast(head.x, head.y, z);
      }
    }
  });
}

}  // namespace ledcube
