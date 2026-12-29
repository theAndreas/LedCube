// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/effect/Dna.h"

#include <stdint.h>
#include <utl/limits.h>

#include "ledcube/Frame.h"
#include "ledcube/effect/circle.h"
#include "ledcube/effect/progress.h"
#include "ledcube/graphics/draw.h"
#include "ledcube/math/sine.h"

namespace ledcube {
namespace {

using Settings = internal::DnaSettings;

constexpr uint8_t kMoving{Settings::kMovingSteps};
constexpr uint8_t kClosingStart{Settings::kClosedSteps + kMoving +
                                Settings::kOpenSteps};

// A rung in every second layer, so that each reads as one.
constexpr uint8_t kLayersPerRung{2u};
// Across the gap that a rung torn in two leaves.
constexpr uint8_t kGap{4u};

// The steps the fork is away from the bottom at `step`: kMoving where the helix
// is closed, none where it is open.
uint8_t ForkAt(uint8_t step) {
  uint8_t const opened{internal::StepsInto(
      step, internal::Movement{Settings::kClosedSteps, kMoving})};
  uint8_t const closed{
      internal::StepsInto(step, internal::Movement{kClosingStart, kMoving})};
  return static_cast<uint8_t>((kMoving - opened) + closed);
}

// How far the strands have wound up to the height of `steps` of the fork.
uint8_t WoundAt(uint8_t steps) {
  constexpr uint16_t kWhole{Settings::kAnglePerLayer * kLedsPerSide};
  static_assert(kWhole <= (utl::numeric_limits<int16_t>::Max() / kMoving),
                "an angle within the int of an AVR on its way (T-19)");
  return static_cast<uint8_t>((steps * kWhole) / kMoving);
}

// The steps of the fork at which it passes the layer `z`.
constexpr uint8_t StepsUpTo(uint8_t z) {
  return static_cast<uint8_t>((z * kMoving) / kLedsPerSide);
}

// Lights the voxel of a strand at `angle` in the layer `z`.
void LightOnTheCircle(Frame& frame, uint8_t angle, uint8_t z) {
  Voxel const voxel{internal::OnTheCircle(angle, z)};
  frame.SetVoxel(voxel.x, voxel.y, voxel.z);
}

// Draws the half of a rung torn in two that hangs on the strand at `angle`.
void DrawHalfARung(Frame& frame, uint8_t angle, uint8_t z) {
  Voxel const end{ToCoordinateOnACircle(Cosine(angle), kGap),
                  ToCoordinateOnACircle(Sine(angle), kGap), z};
  // Cannot fail: both ends lie within the cube.
  DrawLine(frame, internal::OnTheCircle(angle, z), end);
}

}  // namespace

Dna::Dna(uint16_t milliseconds_per_step)
    : milliseconds_per_step_{milliseconds_per_step} {}

void Dna::Step() { step_++; }

void Dna::Draw(Frame& frame) const {
  frame.ClearVoxels();
  uint8_t const fork{ForkAt(step_)};
  auto const turned{static_cast<uint8_t>(step_ * Settings::kAnglePerStep)};
  for (uint_fast8_t i{0u}; i < kLedsPerSide; i++) {
    auto const z{static_cast<uint8_t>(i)};
    uint8_t const height{StepsUpTo(z)};
    bool const is_closed{height < fork};
    // Above the fork the strands wind no further.
    uint8_t const wound{WoundAt(is_closed ? height : fork)};
    auto const angle{static_cast<uint8_t>(turned + wound)};
    auto const opposite{static_cast<uint8_t>(angle + kHalfTurn)};
    bool const has_a_rung{(z % kLayersPerRung) == 0u};
    if (!has_a_rung) {
      LightOnTheCircle(frame, angle, z);
      LightOnTheCircle(frame, opposite, z);
    } else if (is_closed) {
      internal::DrawDiameter(frame, angle, z);
    } else {
      DrawHalfARung(frame, angle, z);
      DrawHalfARung(frame, opposite, z);
    }
  }
}

}  // namespace ledcube
