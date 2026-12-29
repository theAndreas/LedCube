// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/effect/NorthernLights.h"

#include <stdint.h>

#include "ledcube/Frame.h"
#include "ledcube/math/sine.h"

namespace ledcube {
namespace {

using Settings = internal::NorthernLightsSettings;

// The curtains hang along x: the rows along y that each folds between, and the
// layers its rays begin at.
struct Curtain {
  uint8_t middle;
  uint8_t bottom;
};
constexpr Curtain kNear{1u, 1u};
constexpr Curtain kFar{5u, 3u};
constexpr uint8_t kFold{1u};

// The least and how much more than it a wave reaches at the most.
struct Swell {
  uint8_t least;
  uint8_t more;
};

// In 256ths of a turn: how far a fold and a ray are on from a voxel to the
// next.
constexpr uint8_t kFoldPerVoxel{28u};
constexpr uint8_t kRayPerVoxel{72u};

// How high a ray reaches above its lowest voxel.
constexpr Swell kRay{1u, 3u};

// The value of `swell` as the wave at `angle` goes.
uint8_t Swelling(Swell swell, uint8_t angle) {
  auto const above{static_cast<int16_t>(Sine(angle) + internal::kWavePeak)};
  return static_cast<uint8_t>(
      swell.least +
      (((above * swell.more) + internal::kWavePeak) / internal::kWaveRange));
}

void DrawCurtain(Frame& frame, Curtain curtain, uint8_t angle) {
  auto const rays{static_cast<uint8_t>(angle * Settings::kRaySpeed)};
  Swell const folds{static_cast<uint8_t>(curtain.middle - kFold), 2u * kFold};
  for (uint8_t x{0u}; x < kLedsPerSide; x++) {
    auto const fold{static_cast<uint8_t>(angle + (x * kFoldPerVoxel))};
    uint8_t const y{Swelling(folds, fold)};
    auto const ray{static_cast<uint8_t>(rays + (x * kRayPerVoxel))};
    uint8_t const height{Swelling(kRay, ray)};
    for (uint8_t up{0u}; up <= height; up++) {
      frame.SetVoxel(x, y, static_cast<uint8_t>(curtain.bottom + up));
    }
  }
}

}  // namespace

NorthernLights::NorthernLights(uint16_t milliseconds_per_step)
    : milliseconds_per_step_{milliseconds_per_step} {}

void NorthernLights::Step() {
  angle_ = static_cast<uint8_t>(angle_ + Settings::kAnglePerStep);
}

void NorthernLights::Draw(Frame& frame) const {
  frame.ClearVoxels();
  DrawCurtain(frame, kNear, angle_);
  // The far one drifts the other way.
  DrawCurtain(frame, kFar, static_cast<uint8_t>((2 * kHalfTurn) - angle_));
}

}  // namespace ledcube
