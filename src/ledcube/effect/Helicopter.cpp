// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/effect/Helicopter.h"

#include <Utl.h>
#include <stdint.h>
#include <utl/attributes.h>

#include "ledcube/Frame.h"
#include "ledcube/effect/circle.h"
#include "ledcube/effect/progress.h"
#include "ledcube/effect/small_cube.h"
#include "ledcube/graphics/draw.h"
#include "ledcube/math/sine.h"

namespace ledcube {
namespace {

using Settings = internal::HelicopterSettings;

using internal::Movement;
using internal::StepsInto;

constexpr uint8_t kSpin{Settings::kSpinSteps};
constexpr uint8_t kClimb{Settings::kClimbSteps};
constexpr uint8_t kHover{Settings::kHoverSteps};

// When it starts to hover, to sink and to run down.
constexpr uint8_t kHoverStart{kSpin + kClimb};
constexpr uint8_t kSinkStart{kHoverStart + kHover};
constexpr uint8_t kRunDownStart{kSinkStart + kClimb};

// The helicopter is 4 voxels high, the rotor its highest layer.
constexpr uint8_t kRotor{3u};
constexpr uint8_t kHighest{kLastCoordinate - kRotor};

// Its cabin stands on the four columns about the axis, and its nose is this far
// across, on the side away from the tail.
constexpr uint8_t kCabin{3u};
constexpr uint8_t kNose{4u};

// How high it flies at `step`.
uint8_t HeightAt(uint8_t step) {
  uint8_t const climbed{StepsInto(step, Movement{kSpin, kClimb})};
  uint8_t const sunk{StepsInto(step, Movement{kSinkStart, kClimb})};
  auto const flown{static_cast<uint8_t>(climbed - sunk)};
  // Half a layer more, as the division rounds down.
  constexpr uint8_t kHalf{kClimb / 2u};
  return static_cast<uint8_t>(((flown * kHighest) + kHalf) / kClimb);
}

// How far its rotor turns on the step after `step`.
uint8_t SpeedAt(uint8_t step) {
  uint8_t const gathered{StepsInto(step, Movement{0u, kSpin})};
  uint8_t const lost{StepsInto(step, Movement{kRunDownStart, kSpin})};
  return static_cast<uint8_t>(((gathered - lost) * Settings::kFullSpeed) /
                              kSpin);
}

// Where the helicopter is: its lowest layer, and where its tail points.
struct Position {
  uint8_t z;
  uint8_t heading;
};

// Draws the tail and, away from it, the nose.
void DrawTailAndNose(Frame& frame, Position position) {
  auto const boom{static_cast<uint8_t>(position.z + 1u)};
  Voxel const end{internal::OnTheCircle(position.heading, boom)};
  Voxel const root{ToCoordinateOnACircle(Cosine(position.heading), 1u),
                   ToCoordinateOnACircle(Sine(position.heading), 1u), boom};
  // Cannot fail: the helicopter lies within the cube.
  utl::Discard(DrawLine(frame, root, end));
  // The fin.
  frame.SetVoxel(end.x, end.y, static_cast<uint8_t>(boom + 1u));
  auto const ahead{static_cast<uint8_t>(position.heading + kHalfTurn)};
  frame.SetVoxel(ToCoordinateOnACircle(Cosine(ahead), kNose),
                 ToCoordinateOnACircle(Sine(ahead), kNose), position.z);
}

}  // namespace

Helicopter::Helicopter(uint16_t milliseconds_per_step)
    : milliseconds_per_step_{milliseconds_per_step} {}

void Helicopter::Step() {
  rotor_ = static_cast<uint8_t>(rotor_ + SpeedAt(step_));
  step_++;
}

void Helicopter::Draw(Frame& frame) const {
  frame.ClearVoxels();
  uint8_t const z{HeightAt(step_)};
  internal::DrawSmallCube(frame, Voxel{kCabin, kCabin, z});
  uint8_t const hovered{StepsInto(step_, Movement{kHoverStart, kHover})};
  // A whole turn, after which it heads where it did.
  auto const heading{
      static_cast<uint8_t>((hovered * (2 * kHalfTurn)) / kHover)};
  DrawTailAndNose(frame, Position{z, heading});
  auto const mast{static_cast<uint8_t>(z + (kRotor - 1u))};
  frame.SetVoxel(kCabin, kCabin, mast);
  frame.SetVoxel(kCabin + 1u, kCabin + 1u, mast);
  internal::DrawDiameter(frame, rotor_, static_cast<uint8_t>(z + kRotor));
}

}  // namespace ledcube
