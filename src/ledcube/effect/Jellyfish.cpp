// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/effect/Jellyfish.h"

#include <stdint.h>

#include "ledcube/Frame.h"
#include "ledcube/math/sine.h"

namespace ledcube {
namespace {

using Settings = internal::JellyfishSettings;

constexpr uint8_t kPhasePerStep{internal::kWholePulse /
                                Settings::kStepsPerPulse};
// The layers it rises while its bell narrows, and the part of a pulse each
// takes.
constexpr uint8_t kLayersPerPulse{2u};
constexpr uint8_t kPhasePerLayer{kHalfTurn / kLayersPerPulse};

// The diameter of the rim, in voxels: 5 in the middle of a pulse, 7 open and 3
// narrow.
constexpr uint8_t kRimMiddle{5u};
constexpr uint8_t kRimReach{2u};

// Its layers, counted down from the top of the bell: the top, a ring below it,
// the rim, and four of tentacles.
constexpr uint8_t kTop{0u};
constexpr uint8_t kShoulder{1u};
constexpr uint8_t kRim{2u};
constexpr uint8_t kJellyfishLayers{7u};
static_assert((((internal::kJellyfishSteps / Settings::kStepsPerPulse) + 1u) *
               kLayersPerPulse) == (kJellyfishLayers + kLastCoordinate),
              "it is done as its lowest layer leaves the cube");

// Circles are drawn from 45 degrees on: a ring by points close enough to touch,
// the tentacles by the four on the diagonals.
constexpr uint8_t kFirstAngle{kQuarterTurn / 2u};
constexpr uint16_t kTurn{2u * kHalfTurn};
constexpr uint8_t kBetweenRingPoints{8u};

// A circle about the central axis.
struct Circle {
  uint8_t diameter;
  uint8_t z;
};

// Lights points of `circle`, each `apart` from the next, in 256ths of a turn.
void DrawPoints(Frame& frame, Circle circle, uint8_t apart) {
  for (uint_fast16_t turned{0u}; turned < kTurn; turned += apart) {
    auto const angle{static_cast<uint8_t>(kFirstAngle + turned)};
    frame.SetVoxel(ToCoordinateOnACircle(Cosine(angle), circle.diameter),
                   ToCoordinateOnACircle(Sine(angle), circle.diameter),
                   circle.z);
  }
}

void DrawRing(Frame& frame, Circle circle) {
  DrawPoints(frame, circle, kBetweenRingPoints);
}

// The diameter of the rim at `phase` of a pulse, in 256ths.
uint8_t RimAt(uint8_t phase) {
  return static_cast<uint8_t>(
      internal::Swung(kRimMiddle, kRimReach, Cosine(phase)));
}

// The layers it has risen at `phase` of a pulse: all of them once its bell is
// narrow, as it glides while the bell opens.
uint8_t RisenAt(uint8_t phase) {
  return (phase < kHalfTurn) ? static_cast<uint8_t>(phase / kPhasePerLayer)
                             : kLayersPerPulse;
}

// A layer of the jellyfish: how far below the top of its bell it lies, below
// kJellyfishLayers, and where it is in the cube.
struct Slice {
  uint8_t below_the_top;
  uint8_t z;
};

void DrawSlice(Frame& frame, Slice slice, uint8_t phase) {
  uint8_t const rim{RimAt(phase)};
  if (slice.below_the_top == kTop) {
    // Filled, ring by ring, up to two voxels narrower than the ring below.
    for (uint_fast8_t diameter{0u}; diameter < (rim - 2u); diameter++) {
      DrawRing(frame, Circle{static_cast<uint8_t>(diameter), slice.z});
    }
  } else if (slice.below_the_top == kShoulder) {
    DrawRing(frame, Circle{static_cast<uint8_t>(rim - 1u), slice.z});
  } else if (slice.below_the_top == kRim) {
    DrawRing(frame, Circle{rim, slice.z});
  } else {
    auto const lag{
        static_cast<uint8_t>((slice.below_the_top - kRim) * Settings::kLag)};
    uint8_t const followed{RimAt(static_cast<uint8_t>(phase - lag))};
    DrawPoints(frame, Circle{static_cast<uint8_t>(followed - 1u), slice.z},
               kQuarterTurn);
  }
}

}  // namespace

Jellyfish::Jellyfish(uint16_t milliseconds_per_step)
    : milliseconds_per_step_{milliseconds_per_step} {}

void Jellyfish::Step() {
  if (IsDone()) {
    return;
  }
  step_++;
}

void Jellyfish::Draw(Frame& frame) const {
  auto const phase{static_cast<uint8_t>(step_ * kPhasePerStep)};
  auto const pulses{static_cast<uint8_t>(step_ / Settings::kStepsPerPulse)};
  // The layer of the top of its bell, above the cube at last.
  auto const top{
      static_cast<uint8_t>((pulses * kLayersPerPulse) + RisenAt(phase))};

  frame.ClearVoxels();
  for (uint_fast8_t below{0u}; below < kJellyfishLayers; below++) {
    // Below the cube it wraps around to above 7.
    auto const z{static_cast<uint8_t>(top - below)};
    if (internal::IsInside(z)) {
      DrawSlice(frame, Slice{static_cast<uint8_t>(below), z}, phase);
    }
  }
}

}  // namespace ledcube
