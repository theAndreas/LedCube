// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/effect/FerrisWheel.h"

#include <Utl.h>
#include <stdint.h>
#include <utl/attributes.h>

#include "ledcube/Frame.h"
#include "ledcube/graphics/draw.h"
#include "ledcube/math/sine.h"

namespace ledcube {
namespace {

using Settings = internal::FerrisWheelSettings;

constexpr uint16_t kTurn{256u};

// From the front to the back: a leg, a wheel, the cabins, a wheel, a leg.
constexpr uint8_t kFrontLeg{1u};
constexpr uint8_t kFrontWheel{2u};
constexpr uint8_t kCabinStart{3u};
constexpr uint8_t kCabinEnd{4u};
constexpr uint8_t kBackWheel{5u};
constexpr uint8_t kBackLeg{6u};

// The lower left corners of the cabins lie on a circle about 3, as a cabin is
// two voxels wide.
constexpr uint8_t kCornerRadius{(kLastCoordinate - 1u) / 2u};
constexpr uint8_t kWheelDiameter{2u * kCornerRadius};

// Cannot fail where both ends lie within the cube, as all here do.
void DrawWithin(Frame& frame, Voxel from, Voxel to) {
  utl::Discard(DrawLine(frame, from, to));
}

uint8_t CornerAt(int8_t wave) {
  return static_cast<uint8_t>(
      internal::Swung(kCornerRadius, kCornerRadius, wave));
}

void DrawCabin(Frame& frame, uint8_t angle) {
  uint8_t const y{CornerAt(Cosine(angle))};
  uint8_t const z{CornerAt(Sine(angle))};
  auto const right{static_cast<uint8_t>(y + 1u)};
  auto const top{static_cast<uint8_t>(z + 1u)};
  // Cannot fail: both corners lie within the cube.
  utl::Discard(DrawBox(frame, Voxel{kCabinStart, y, z},
                       Voxel{kCabinEnd, right, top}, BoxStyle::kFilled));
}

// The point of the wheel at `x` where the cabin at `angle` hangs.
Voxel RimAt(uint8_t x, uint8_t angle) {
  return Voxel{x, ToCoordinateOnACircle(Cosine(angle), kWheelDiameter),
               ToCoordinateOnACircle(Sine(angle), kWheelDiameter)};
}

// Two spokes in a line, from `angle` to the one opposite.
void DrawSpokes(Frame& frame, uint8_t x, uint8_t angle) {
  auto const opposite{static_cast<uint8_t>(angle + kHalfTurn)};
  DrawWithin(frame, RimAt(x, angle), RimAt(x, opposite));
}

// Two legs from the hub to the ground.
void DrawLegs(Frame& frame, uint8_t x) {
  constexpr uint8_t kHubStart{(kLedsPerSide / 2u) - 1u};
  constexpr uint8_t kHubEnd{kHubStart + 1u};
  constexpr uint8_t kFootStart{1u};
  constexpr uint8_t kFootEnd{kLastCoordinate - kFootStart};
  DrawWithin(frame, Voxel{x, kHubStart, kHubStart}, Voxel{x, kFootStart, 0u});
  DrawWithin(frame, Voxel{x, kHubEnd, kHubStart}, Voxel{x, kFootEnd, 0u});
}

uint8_t AngleOf(uint_fast8_t cabin) {
  return static_cast<uint8_t>((cabin * kTurn) / Settings::kCabins);
}

}  // namespace

FerrisWheel::FerrisWheel(uint16_t milliseconds_per_step)
    : milliseconds_per_step_{milliseconds_per_step} {}

void FerrisWheel::Step() {
  angle_ = static_cast<uint8_t>(angle_ + Settings::kTurnPerStep);
}

void FerrisWheel::Draw(Frame& frame) const {
  frame.ClearVoxels();
  DrawLegs(frame, kFrontLeg);
  DrawLegs(frame, kBackLeg);
  for (uint_fast8_t cabin{0u}; cabin < Settings::kCabins; cabin++) {
    DrawCabin(frame, static_cast<uint8_t>(angle_ + AngleOf(cabin)));
  }
  for (uint_fast8_t cabin{0u}; cabin < (Settings::kCabins / 2u); cabin++) {
    auto const angle{static_cast<uint8_t>(angle_ + AngleOf(cabin))};
    DrawSpokes(frame, kFrontWheel, angle);
    DrawSpokes(frame, kBackWheel, angle);
  }
}

}  // namespace ledcube
