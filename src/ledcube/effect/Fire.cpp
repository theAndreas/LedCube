// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/effect/Fire.h"

#include <stdint.h>

#include "ledcube/Frame.h"
#include "ledcube/effect/random.h"

namespace ledcube {
namespace {

constexpr uint8_t kBottom{0u};
// The layer of a spark that is out: the embers' own, where no spark is drawn.
constexpr uint8_t kOut{kBottom};
constexpr uint8_t kFirstLayer{1u};
// A spark that is out comes in again with a chance of 1 in 4 a step.
constexpr uint32_t kChanceToComeIn{4u};

// A row of embers, each voxel lit with a chance of a half.
uint8_t EmbersOfChance() {
  return static_cast<uint8_t>(internal::EffectRandom()());
}

uint8_t CoordinateOfChance() {
  return static_cast<uint8_t>(internal::EffectRandom().Below(kLedsPerSide));
}

bool ComesIn() { return internal::EffectRandom().Below(kChanceToComeIn) == 0u; }

// The layer of a spark a step after `layer`: out with a chance of `layer` in
// 8, else a layer higher, and out above the top.
uint8_t RisenOrOut(uint8_t layer) {
  bool const goes_out{internal::EffectRandom().Below(kLedsPerSide) < layer};
  auto const risen{static_cast<uint8_t>(layer + 1u)};
  bool const above_the_top{risen == kLedsPerSide};
  return (goes_out || above_the_top) ? kOut : risen;
}

}  // namespace

void Fire::Step() {
  for (uint8_t& row : embers_) {
    row = EmbersOfChance();
  }
  for (Voxel& spark : sparks_) {
    if (spark.z != kOut) {
      spark.z = RisenOrOut(spark.z);
    } else if (ComesIn()) {
      uint8_t const x{CoordinateOfChance()};
      uint8_t const y{CoordinateOfChance()};
      spark = Voxel{x, y, kFirstLayer};
    } else {
      // It stays out for this step.
    }
  }
}

void Fire::Draw(Frame& frame) const {
  frame.ClearVoxels();
  for (uint_fast8_t y{0u}; y < kLedsPerSide; y++) {
    frame.SetVoxelsXFast(static_cast<uint8_t>(y), kBottom, embers_[y]);
  }
  for (Voxel const& spark : sparks_) {
    if (spark.z != kOut) {
      frame.SetVoxelFast(spark.x, spark.y, spark.z);
    }
  }
}

}  // namespace ledcube
