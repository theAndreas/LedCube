// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/effect/Pipes.h"

#include <stdint.h>

#include "ledcube/Frame.h"
#include "ledcube/effect/random.h"
#include "ledcube/effect/way.h"
#include "ledcube/graphics/VoxelOrder.h"

namespace ledcube {
namespace {

using Settings = internal::PipesSettings;

constexpr uint16_t kVoxels{kLedsPerSide * kLedsPerSide * kLedsPerSide};
// The states a VoxelOrder starts at, 1 to 511.
constexpr uint32_t kOrders{kVoxels - 1u};
constexpr Voxel kNowhere{kLedsPerSide, kLedsPerSide, kLedsPerSide};

bool IsDark(Frame const& frame, Voxel voxel) {
  return frame.GetVoxel(voxel.x, voxel.y, voxel.z) == 0u;
}

uint8_t WayOfChance() {
  return static_cast<uint8_t>(internal::EffectRandom().Below(internal::kWays));
}

}  // namespace

namespace internal {

bool CanGrowTo(Frame const& pipes, Voxel voxel) {
  return IsInside(voxel) && IsDark(pipes, voxel) &&
         (LitBeside(pipes, voxel) == 1u);
}

uint8_t WayOn(uint8_t way, Frame const& pipes, Voxel end) {
  bool const bends{EffectRandom().Below(Settings::kBendsOneIn) == 0u};
  if (!bends && CanGrowTo(pipes, NextOn(way, end))) {
    return way;
  }
  return FirstFreeWay(WayOfChance(), end, [&pipes](Voxel voxel) {
    return CanGrowTo(pipes, voxel);
  });
}

Voxel PlaceForAPipe(Frame const& pipes) {
  auto const start{static_cast<uint16_t>(EffectRandom().Below(kOrders) + 1u)};
  VoxelOrder order{start};
  for (uint_fast16_t i{0u}; i < kVoxels; i++) {
    Voxel const voxel{order.Next()};
    if (IsDark(pipes, voxel) && (LitBeside(pipes, voxel) == 0u)) {
      return voxel;
    }
  }
  return kNowhere;
}

}  // namespace internal

Pipes::Pipes(uint16_t milliseconds_per_step)
    : milliseconds_per_step_{milliseconds_per_step} {}

void Pipes::GrowTo(Voxel voxel) {
  pipes_.SetVoxel(voxel.x, voxel.y, voxel.z);
  end_ = voxel;
}

void Pipes::Step() {
  if (IsDone()) {
    return;
  }
  if (way_ < internal::kWays) {
    way_ = internal::WayOn(way_, pipes_, end_);
    if (way_ < internal::kWays) {
      GrowTo(internal::NextOn(way_, end_));
    }
    return;
  }
  Voxel const place{internal::PlaceForAPipe(pipes_)};
  if (internal::IsInside(place)) {
    GrowTo(place);
    way_ = WayOfChance();
  } else {
    rested_++;
  }
}

void Pipes::Draw(Frame& frame) const { frame = pipes_; }

}  // namespace ledcube
