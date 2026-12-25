// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/animation/TransitionRun.h"

#include <Utl.h>
#include <stdint.h>
#include <utl/utility.h>

#include "ledcube/Frame.h"
#include "ledcube/animation/Transition.h"
#include "ledcube/graphics/VoxelOrder.h"

namespace ledcube {
namespace internal {
namespace {

constexpr uint16_t kMillisecondsPerTenth{100u};
constexpr uint16_t kVoxels{512u};
constexpr uint16_t kPlanes{kLedsPerSide};

bool IsNamed(Transition transition) {
  return utl::to_underlying(transition) <=
         utl::to_underlying(Transition::kWipeAlongY);
}

}  // namespace

void TransitionRun::Start(uint32_t now, Transition transition, uint8_t tenths) {
  bool const runs{IsNamed(transition) && (tenths != 0u)};
  transition_ = runs ? transition : Transition::kCut;
  milliseconds_ = static_cast<uint16_t>(tenths * kMillisecondsPerTenth);
  started_ = now;
  taken_ = 0u;
  order_ = VoxelOrder{kFirstVoxel};
}

void TransitionRun::Apply(Frame& frame, Frame const& picture, uint32_t now) {
  uint16_t const reached{ReachedBy(now)};
  while (taken_ < reached) {
    TakeOver(frame, picture, taken_);
    taken_ = static_cast<uint16_t>(taken_ + 1u);
  }
  if (taken_ == Units()) {
    transition_ = Transition::kCut;
  }
}

uint16_t TransitionRun::ReachedBy(uint32_t now) const {
  // A difference, which holds across the clock's overflow (H-2).
  uint32_t const elapsed{now - started_};
  uint32_t const units{Units()};
  if (elapsed >= milliseconds_) {
    return static_cast<uint16_t>(units);
  }
  // In 32 bits, as 512 units times 25500 ms overflow 16 (T-19).
  return static_cast<uint16_t>((units * elapsed) / milliseconds_);
}

uint16_t TransitionRun::Units() const {
  return (transition_ == Transition::kDissolve) ? kVoxels : kPlanes;
}

// Called only while it runs, so the transition is a dissolve or a wipe.
void TransitionRun::TakeOver(Frame& frame, Frame const& picture,
                             uint16_t unit) {
  if (transition_ == Transition::kDissolve) {
    TakeOverVoxel(frame, picture);
  } else {
    bool const downward{transition_ == Transition::kWipeDown};
    // A wipe has 8 planes, so a unit fits a byte.
    uint8_t const step{static_cast<uint8_t>(unit)};
    uint8_t const plane{downward ? static_cast<uint8_t>(kLastCoordinate - step)
                                 : step};
    TakeOverPlane(frame, picture, plane);
  }
}

void TransitionRun::TakeOverVoxel(Frame& frame, Frame const& picture) {
  Voxel const voxel{order_.Next()};
  frame.WriteVoxel(voxel.x, voxel.y, voxel.z,
                   picture.GetVoxel(voxel.x, voxel.y, voxel.z) != 0u);
}

void TransitionRun::TakeOverPlane(Frame& frame, Frame const& picture,
                                  uint8_t plane) const {
  for (uint8_t i{0u}; i < kLedsPerSide; i++) {
    if (transition_ == Transition::kWipeAlongX) {
      frame.SetVoxelsY(plane, i, picture.GetVoxelsY(plane, i));
    } else if (transition_ == Transition::kWipeAlongY) {
      frame.SetVoxelsX(plane, i, picture.GetVoxelsX(plane, i));
    } else {
      frame.SetVoxelsX(i, plane, picture.GetVoxelsX(i, plane));
    }
  }
}

}  // namespace internal
}  // namespace ledcube
