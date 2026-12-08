// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/animation/TransitionRun.h"

#include <Utl.h>
#include <stdint.h>
#include <utl/bit.h>

#include "ledcube/Frame.h"
#include "ledcube/animation/Transition.h"

namespace ledcube {
namespace internal {
namespace {

using Word = utl::Bit<uint16_t>;

constexpr uint16_t kMillisecondsPerTenth{100u};
// The voxels of the cube, which the dissolve takes over, and the planes,
// which a wipe does.
constexpr uint16_t kVoxels{512u};
constexpr uint16_t kPlanes{kLedsPerSide};
// The taps of x^9 + x^5 + 1, a Galois LFSR of 9 bits, which runs through
// every state but 0, 511 of them, before it repeats; the voxel 0, which it
// never gives, is taken over last.
constexpr uint16_t kTaps{0x110u};
constexpr uint16_t kStates{kVoxels - 1u};
// The 3 bits of a coordinate in the number of a voxel: x lowest, then y, z.
constexpr uint16_t kCoordinate{0x7u};
constexpr uint8_t kBitsPerCoordinate{3u};

bool IsNamed(Transition transition) {
  return static_cast<uint8_t>(transition) <=
         static_cast<uint8_t>(Transition::kWipeAlongY);
}

uint8_t CoordinateOf(uint16_t voxel, Axis axis) {
  uint8_t const index{static_cast<uint8_t>(axis)};
  uint8_t const shift{static_cast<uint8_t>(index * kBitsPerCoordinate)};
  return static_cast<uint8_t>(Word::ReadBitGroup(voxel, kCoordinate, shift));
}

}  // namespace

void TransitionRun::Start(uint32_t now, Transition transition, uint8_t tenths) {
  bool const runs{IsNamed(transition) && (tenths != 0u)};
  transition_ = runs ? transition : Transition::kCut;
  milliseconds_ = static_cast<uint16_t>(tenths * kMillisecondsPerTenth);
  started_ = now;
  taken_ = 0u;
  next_voxel_ = 1u;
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
  // In 32 bits: 512 units of 25500 ms overflow 16 (T-19).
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

// The next voxel of the LFSR's order, or the voxel 0 once it ran through it.
void TransitionRun::TakeOverVoxel(Frame& frame, Frame const& picture) {
  uint16_t const voxel{(taken_ < kStates) ? next_voxel_ : uint16_t{0u}};
  uint8_t const x{CoordinateOf(voxel, Axis::kX)};
  uint8_t const y{CoordinateOf(voxel, Axis::kY)};
  uint8_t const z{CoordinateOf(voxel, Axis::kZ)};
  frame.WriteVoxelFast(x, y, z, picture.GetVoxelFast(x, y, z) != 0u);
  bool const tap{Word::ReadBit(next_voxel_, 0u)};
  uint16_t const shifted{Word::ShiftDown(next_voxel_, 1u)};
  next_voxel_ = tap ? Word::ToggleBitGroup(shifted, kTaps) : shifted;
}

void TransitionRun::TakeOverPlane(Frame& frame, Frame const& picture,
                                  uint8_t plane) const {
  for (uint8_t i{0u}; i < kLedsPerSide; i++) {
    if (transition_ == Transition::kWipeAlongX) {
      frame.SetVoxelsYFast(plane, i, picture.GetVoxelsYFast(plane, i));
    } else if (transition_ == Transition::kWipeAlongY) {
      frame.SetVoxelsXFast(plane, i, picture.GetVoxelsXFast(plane, i));
    } else {
      frame.SetVoxelsXFast(i, plane, picture.GetVoxelsXFast(i, plane));
    }
  }
}

}  // namespace internal
}  // namespace ledcube
