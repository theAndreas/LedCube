// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/effect/MoebiusStrip.h"

#include <Utl.h>
#include <stdint.h>
#include <utl/attributes.h>

#include "ledcube/Frame.h"
#include "ledcube/graphics/draw.h"
#include "ledcube/math/sine.h"

namespace ledcube {
namespace {

using Settings = internal::MoebiusStripSettings;

// The diameter of the strip's middle, in voxels, and how far its edges reach
// inward and outward of it where it lies flat.
constexpr uint8_t kMiddleDiameter{4u};
constexpr uint8_t kDiameterReach{3u};
static_assert((kMiddleDiameter + kDiameterReach) <= kLastCoordinate,
              "the strip stays within the cube");

// How far an edge of the strip lies outward and upward of its middle, values of
// Cosine() and Sine().
struct Lean {
  int8_t outward;
  int8_t upward;
};

// The point at `angle` of the edge that leans by `lean`.
Voxel EdgeAt(uint8_t angle, Lean lean) {
  auto const diameter{static_cast<uint8_t>(
      internal::Swung(kMiddleDiameter, kDiameterReach, lean.outward))};
  return Voxel{ToCoordinateOnACircle(Cosine(angle), diameter),
               ToCoordinateOnACircle(Sine(angle), diameter),
               ToCoordinate(lean.upward)};
}

// Lights the line across the strip at `angle`.
void DrawAcross(Frame& frame, uint8_t angle) {
  // Half a turn a round: past a round it is the same line, its ends swapped.
  auto const tilt{static_cast<uint8_t>(angle / 2u)};
  int8_t const outward{Cosine(tilt)};
  int8_t const upward{Sine(tilt)};
  Voxel const edge{EdgeAt(angle, Lean{outward, upward})};
  Voxel const opposite{EdgeAt(angle, Lean{static_cast<int8_t>(-outward),
                                          static_cast<int8_t>(-upward)})};
  // Cannot fail: both ends lie within the cube.
  utl::Discard(DrawLine(frame, edge, opposite));
}

}  // namespace

MoebiusStrip::MoebiusStrip(uint16_t milliseconds_per_step)
    : milliseconds_per_step_{milliseconds_per_step} {}

void MoebiusStrip::Step() {
  angle_ = static_cast<uint8_t>(angle_ + Settings::kTurnPerStep);
}

void MoebiusStrip::Draw(Frame& frame) const {
  frame.ClearVoxels();
  for (uint_fast8_t line{0u}; line < Settings::kLines; line++) {
    auto const behind{static_cast<uint8_t>(line * Settings::kTurnPerStep)};
    DrawAcross(frame, static_cast<uint8_t>(angle_ - behind));
  }
}

}  // namespace ledcube
