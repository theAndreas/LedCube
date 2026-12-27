// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/effect/Radar.h"

#include <stdint.h>

#include "ledcube/Frame.h"
#include "ledcube/effect/random.h"
#include "ledcube/graphics/draw.h"
#include "ledcube/math/sine.h"

namespace ledcube {
namespace {

using Settings = internal::RadarSettings;

constexpr uint16_t kTurn{256u};
// The beam starts on a circle of a voxel about the axis, in the middle voxel on
// its side, and ends on one as wide as the cube.
constexpr uint8_t kBeamStart{1u};
constexpr uint8_t kBeamEnd{kLastCoordinate};
// The circles of the targets, 3 to 7 voxels wide: off the axis, where every
// beam starts.
constexpr uint8_t kNarrowest{3u};
constexpr uint8_t kCircles{kLastCoordinate - kNarrowest + 1u};

// The voxel at `angle` on the circle of `diameter` voxels in layer `z`.
Voxel OnACircle(internal::RadarTarget place) {
  return Voxel{ToCoordinateOnACircle(Cosine(place.angle), place.diameter),
               ToCoordinateOnACircle(Sine(place.angle), place.diameter),
               place.z};
}

// The part of a turn the beam at `beam` has gone since it hit `target`.
uint8_t SinceHit(internal::RadarTarget target, uint8_t beam) {
  return static_cast<uint8_t>(beam - target.angle);
}

uint8_t DrawnBelow(uint32_t bound) {
  return static_cast<uint8_t>(internal::EffectRandom().Below(bound));
}

}  // namespace

namespace internal {

bool IsGlowing(RadarTarget target, uint8_t beam) {
  return SinceHit(target, beam) < Settings::kGlow;
}

bool HasGoneOut(RadarTarget target, uint8_t beam) {
  auto const before{static_cast<uint8_t>(beam - Settings::kAnglePerStep)};
  return IsGlowing(target, before) && !IsGlowing(target, beam);
}

RadarTarget TargetAheadOf(uint8_t beam) {
  // Not so far ahead that it would glow from a hit before.
  uint8_t const ahead{DrawnBelow(kTurn - Settings::kGlow)};
  auto const angle{static_cast<uint8_t>(beam + 1u + ahead)};
  auto const diameter{static_cast<uint8_t>(kNarrowest + DrawnBelow(kCircles))};
  return RadarTarget{angle, diameter, DrawnBelow(kLedsPerSide)};
}

}  // namespace internal

Radar::Radar(uint16_t milliseconds_per_step)
    : milliseconds_per_step_{milliseconds_per_step} {}

void Radar::Step() {
  if (!started_) {
    for (internal::RadarTarget& target : targets_) {
      target = internal::TargetAheadOf(beam_);
    }
    started_ = true;
  }
  beam_ = static_cast<uint8_t>(beam_ + Settings::kAnglePerStep);
  for (internal::RadarTarget& target : targets_) {
    if (internal::HasGoneOut(target, beam_)) {
      target = internal::TargetAheadOf(beam_);
    }
  }
}

void Radar::Draw(Frame& frame) const {
  frame.ClearVoxels();
  for (uint_fast8_t layer{0u}; layer < kLedsPerSide; layer++) {
    auto const z{static_cast<uint8_t>(layer)};
    // Cannot fail: both ends lie within the cube.
    DrawLine(frame, OnACircle({beam_, kBeamStart, z}),
             OnACircle({beam_, kBeamEnd, z}));
  }
  if (!started_) {
    return;
  }
  for (internal::RadarTarget const& target : targets_) {
    if (internal::IsGlowing(target, beam_)) {
      Voxel const voxel{OnACircle(target)};
      frame.SetVoxel(voxel.x, voxel.y, voxel.z);
    }
  }
}

}  // namespace ledcube
