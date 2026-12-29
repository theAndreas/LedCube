// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/animation/TransitionRun.h"

#include <stdint.h>

#include "ledcube/Frame.h"
#include "ledcube/animation/Transition.h"
#include "ledcube/animation/transition_order.h"
#include "ledcube/graphics/VoxelOrder.h"

namespace ledcube {
namespace internal {
namespace {

constexpr uint16_t kMillisecondsPerTenth{100u};

void TakeOver(Frame& frame, Frame const& picture, Voxel voxel) {
  frame.WriteVoxel(voxel.x, voxel.y, voxel.z,
                   picture.GetVoxel(voxel.x, voxel.y, voxel.z) != 0u);
}

}  // namespace

void TransitionRun::Start(uint32_t now, Transition transition, uint8_t tenths) {
  bool const runs{(UnitsOf(transition) != 0u) && (tenths != 0u)};
  transition_ = runs ? transition : Transition::kCut;
  milliseconds_ = static_cast<uint16_t>(tenths * kMillisecondsPerTenth);
  started_ = now;
  taken_ = 0u;
  order_ = VoxelOrder{kFirstVoxel};
}

void TransitionRun::Apply(Frame& frame, Frame const& picture, uint32_t now) {
  uint16_t const reached{ReachedBy(now)};
  if (taken_ == reached) {
    return;
  }
  if (transition_ == Transition::kDissolve) {
    TakeOverVoxels(frame, picture, reached);
  } else {
    TakeOverUnits(frame, picture, reached);
  }
  taken_ = reached;
  if (taken_ == UnitsOf(transition_)) {
    transition_ = Transition::kCut;
  }
}

uint16_t TransitionRun::ReachedBy(uint32_t now) const {
  // A difference, which holds across the clock's overflow (H-2).
  uint32_t const elapsed{now - started_};
  uint32_t const units{UnitsOf(transition_)};
  if (elapsed >= milliseconds_) {
    return static_cast<uint16_t>(units);
  }
  // In 32 bits, as 512 units times 25500 ms overflow 16 (T-19).
  return static_cast<uint16_t>((units * elapsed) / milliseconds_);
}

void TransitionRun::TakeOverVoxels(Frame& frame, Frame const& picture,
                                   uint16_t reached) {
  for (uint_fast16_t i{taken_}; i < reached; i++) {
    TakeOver(frame, picture, order_.Next());
  }
}

void TransitionRun::TakeOverUnits(Frame& frame, Frame const& picture,
                                  uint16_t reached) const {
  for (uint_fast8_t z{0u}; z < kLedsPerSide; z++) {
    for (uint_fast8_t y{0u}; y < kLedsPerSide; y++) {
      Voxel const first{0u, static_cast<uint8_t>(y), static_cast<uint8_t>(z)};
      TakeOverRow(frame, picture, first, reached);
    }
  }
}

void TransitionRun::TakeOverRow(Frame& frame, Frame const& picture, Voxel first,
                                uint16_t reached) const {
  for (uint_fast8_t x{0u}; x < kLedsPerSide; x++) {
    Voxel const voxel{static_cast<uint8_t>(x), first.y, first.z};
    uint8_t const unit{UnitOf(transition_, voxel)};
    if ((unit >= taken_) && (unit < reached)) {
      TakeOver(frame, picture, voxel);
    }
  }
}

}  // namespace internal
}  // namespace ledcube
