// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/effect/TorusKnot.h"

#include <stdint.h>

#include "ledcube/Frame.h"
#include "ledcube/math/sine.h"

namespace ledcube {
namespace {

using Settings = internal::TorusKnotSettings;

// The knot's turns about the central axis, and through the hole of the torus.
constexpr uint8_t kTurnsAboutTheAxis{2u};
constexpr uint8_t kTurnsThroughTheHole{3u};

// The diameter of the knot, in voxels: 7 outside and 3 at the hole.
constexpr uint8_t kMiddleDiameter{5u};
constexpr uint8_t kDiameterReach{2u};
static_assert((kMiddleDiameter + kDiameterReach) <= kLastCoordinate,
              "the knot stays within the cube");

// The voxel of the knot at `phase`, in 256ths of it, the knot turned by
// `turned`.
Voxel PlaceOnTheKnot(uint8_t phase, uint8_t turned) {
  auto const about{static_cast<uint8_t>((phase * kTurnsAboutTheAxis) + turned)};
  auto const through{static_cast<uint8_t>(phase * kTurnsThroughTheHole)};
  auto const diameter{static_cast<uint8_t>(
      internal::Swung(kMiddleDiameter, kDiameterReach, Cosine(through)))};
  return Voxel{ToCoordinateOnACircle(Cosine(about), diameter),
               ToCoordinateOnACircle(Sine(about), diameter),
               ToCoordinate(Sine(through))};
}

}  // namespace

TorusKnot::TorusKnot(uint16_t milliseconds_per_step)
    : milliseconds_per_step_{milliseconds_per_step} {}

void TorusKnot::Step() { step_++; }

void TorusKnot::Draw(Frame& frame) const {
  auto const turned{static_cast<uint8_t>(step_ * Settings::kTurnPerStep)};
  frame.ClearVoxels();
  for (uint_fast8_t point{0u}; point < Settings::kPoints; point++) {
    auto const phase{
        static_cast<uint8_t>((step_ - point) * Settings::kPhasePerStep)};
    Voxel const place{PlaceOnTheKnot(phase, turned)};
    frame.SetVoxel(place.x, place.y, place.z);
  }
}

}  // namespace ledcube
