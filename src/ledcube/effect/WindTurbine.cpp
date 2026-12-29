// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/effect/WindTurbine.h"

#include <Utl.h>
#include <stdint.h>
#include <utl/attributes.h>

#include "ledcube/Frame.h"
#include "ledcube/effect/random.h"
#include "ledcube/graphics/draw.h"
#include "ledcube/math/sine.h"
#include "ledcube/math/turn.h"

namespace ledcube {
namespace {

using Settings = internal::WindTurbineSettings;

constexpr uint16_t kTurn{256u};
constexpr uint8_t kBlades{3u};

// Places are in eighths of half a voxel from the center, fine enough to turn
// them.
constexpr int16_t kParts{8};
constexpr int16_t kWidth{kLedsPerSide * kParts};
// How far the rotor is in front of the tower, and how long a blade is.
constexpr int16_t kAhead{3 * kParts};
constexpr int16_t kBladeLength{7};
constexpr int16_t kReach{kBladeLength * kParts};
static_assert(((kReach * kReach) + (kAhead * kAhead)) < (kWidth * kWidth),
              "a rotor within the cube, wherever its head points");

// The tower stands on the four columns about the axis, below the hub.
constexpr Voxel kFootOfTheTower{3u, 3u, 0u};
constexpr Voxel kTopOfTheTower{4u, 4u, 3u};

// The voxel's coordinate at `place` from the center.
constexpr uint8_t ToVoxelAt(int16_t place) {
  return static_cast<uint8_t>((place + kWidth) / (2 * kParts));
}

// Lights the blade at `angle` of a rotor whose head points to `heading`.
void DrawBlade(Frame& frame, uint8_t angle, uint8_t heading) {
  for (int16_t i{0}; i <= kBladeLength; i++) {
    auto const out{static_cast<int16_t>(i * kParts)};
    // On the disc of the rotor: u across it, v upward.
    internal::PlanePoint const level{out, 0};
    internal::PlanePoint const on_the_disc{internal::Turned(level, angle)};
    // From above: the disc in front of the tower, and turned with the head.
    internal::PlanePoint const in_front{on_the_disc.u, -kAhead};
    internal::PlanePoint const place{internal::Turned(in_front, heading)};
    frame.SetVoxel(ToVoxelAt(place.u), ToVoxelAt(place.v),
                   ToVoxelAt(on_the_disc.v));
  }
}

// `speed`, a step nearer to `wanted`.
uint16_t Nearer(uint16_t speed, uint16_t wanted) {
  if (speed == wanted) {
    return speed;
  }
  return static_cast<uint16_t>((speed < wanted)
                                   ? (speed + Settings::kSpeedPerStep)
                                   : (speed - Settings::kSpeedPerStep));
}

// `heading`, a 256th of a turn nearer to `wind`, the shorter way.
uint8_t TurnedTo(uint8_t wind, uint8_t heading) {
  auto const missing{static_cast<uint8_t>(wind - heading)};
  if (missing == 0u) {
    return heading;
  }
  return static_cast<uint8_t>((missing <= kHalfTurn) ? (heading + 1u)
                                                     : (heading - 1u));
}

}  // namespace

WindTurbine::WindTurbine(uint16_t milliseconds_per_step)
    : milliseconds_per_step_{milliseconds_per_step} {}

void WindTurbine::Step() {
  speed_ = Nearer(
      speed_, static_cast<uint16_t>(strength_ * Settings::kSpeedPerStrength));
  rotor_ = static_cast<uint16_t>(rotor_ + speed_);
  heading_ = TurnedTo(wind_, heading_);
  step_++;
  if (step_ == Settings::kStepsPerWind) {
    strength_ = internal::DrawnBelow(Settings::kStrengths);
    wind_ = internal::DrawnBelow(kTurn);
    step_ = 0u;
  }
}

void WindTurbine::Draw(Frame& frame) const {
  frame.ClearVoxels();
  // Cannot fail: the tower lies within the cube.
  utl::Discard(
      DrawBox(frame, kFootOfTheTower, kTopOfTheTower, BoxStyle::kFilled));
  auto const angle{static_cast<uint8_t>(rotor_ / kTurn)};
  for (uint_fast8_t blade{0u}; blade < kBlades; blade++) {
    auto const from_the_first{static_cast<uint8_t>((blade * kTurn) / kBlades)};
    DrawBlade(frame, static_cast<uint8_t>(angle + from_the_first), heading_);
  }
}

}  // namespace ledcube
