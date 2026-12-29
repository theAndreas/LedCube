// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/effect/Flag.h"

#include <stdint.h>

#include "ledcube/Frame.h"
#include "ledcube/math/sine.h"

namespace ledcube {
namespace {

using Settings = internal::FlagSettings;

// The pole, as high as the cube, and the lowest layer of the cloth.
constexpr uint8_t kPoleAtX{0u};
constexpr uint8_t kPoleAtY{3u};
constexpr uint8_t kLowestOfTheCloth{4u};

// Places are in 16ths of a voxel: the middle of the cube, and how much further
// the cloth swings aside with each voxel away from the pole.
constexpr int16_t kParts{16};
constexpr int16_t kMiddle{(kLastCoordinate * kParts) / 2};
constexpr int16_t kSwingPerVoxel{5};
static_assert((kSwingPerVoxel * kLastCoordinate) <= kMiddle,
              "a cloth within the cube");

// The part of a wave from one voxel of the cloth to the next.
constexpr uint8_t kAnglePerVoxel{37u};

}  // namespace

Flag::Flag(uint16_t milliseconds_per_step)
    : milliseconds_per_step_{milliseconds_per_step} {}

void Flag::Step() {
  phase_ = static_cast<uint8_t>(phase_ + Settings::kAnglePerStep);
}

void Flag::Draw(Frame& frame) const {
  frame.ClearVoxels();
  for (uint8_t z{0u}; z < kLedsPerSide; z++) {
    frame.SetVoxel(kPoleAtX, kPoleAtY, z);
  }
  for (uint8_t x{kPoleAtX + 1u}; x < kLedsPerSide; x++) {
    auto const angle{static_cast<uint8_t>((x * kAnglePerVoxel) - phase_)};
    auto const reach{static_cast<int16_t>(x * kSwingPerVoxel)};
    auto const aside{
        static_cast<int16_t>((reach * Sine(angle)) / internal::kWavePeak)};
    auto const y{
        static_cast<uint8_t>((kMiddle + aside + (kParts / 2)) / kParts)};
    for (uint8_t z{kLowestOfTheCloth}; z < kLedsPerSide; z++) {
      frame.SetVoxel(x, y, z);
    }
  }
}

}  // namespace ledcube
