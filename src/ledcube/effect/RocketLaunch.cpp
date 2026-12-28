// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/effect/RocketLaunch.h"

#include <Utl.h>
#include <stdint.h>
#include <utl/attributes.h>

#include "ledcube/Frame.h"
#include "ledcube/effect/random.h"
#include "ledcube/graphics/draw.h"
#include "ledcube/math/sine.h"

namespace ledcube {
namespace {

using internal::kAmongStars;
using internal::kIgnition;
using internal::kLeaving;
using internal::kLiftOff;
using Settings = internal::RocketLaunchSettings;

// The rocket, from the layer of its fins up: a body of 2 x 2 voxels that starts
// a layer above their lower end.
constexpr uint8_t kBodyStart{3u};
constexpr uint8_t kBodyEnd{4u};
constexpr uint8_t kBodyLayers{4u};
constexpr uint8_t kFinStart{kBodyStart - 1u};
constexpr uint8_t kFinEnd{kBodyEnd + 1u};
constexpr uint8_t kFinLayers{2u};
// The flame, from the lower end of the fins down.
constexpr uint8_t kFlameLayers{2u};
constexpr uint8_t kLongFlameLayers{3u};

// The layer its fins are in while it flies: the flame below fits in.
constexpr uint8_t kFlightLayer{2u};
// It rises by the square of the steps, over these.
constexpr uint8_t kRisingParts{128u};
constexpr uint8_t kLeavingParts{32u};
static_assert(((internal::kRisingSteps * internal::kRisingSteps) /
               kRisingParts) == kFlightLayer,
              "it rises to where it flies");
static_assert((kFlightLayer +
               ((internal::kLeavingSteps * internal::kLeavingSteps) /
                kLeavingParts)) >= (kLedsPerSide + kLongFlameLayers),
              "the end of its flame has left the cube at the end");

// The puffs of smoke, each the golden angle on from the one before.
constexpr uint8_t kGoldenAngle{98u};
constexpr uint8_t kPuffSteps{12u};
constexpr uint8_t kPuffs{(kAmongStars - kPuffSteps) - kIgnition};

uint8_t Risen(uint8_t steps, uint8_t parts) {
  return static_cast<uint8_t>((steps * steps) / parts);
}

// The layer the fins of the rocket are in at `step`.
uint8_t LayerAt(uint8_t step) {
  if (step < kLiftOff) {
    return 0u;
  }
  if (step < kAmongStars) {
    return Risen(static_cast<uint8_t>(step - kLiftOff), kRisingParts);
  }
  if (step < kLeaving) {
    return kFlightLayer;
  }
  auto const leaving{static_cast<uint8_t>(step - kLeaving)};
  return static_cast<uint8_t>(kFlightLayer + Risen(leaving, kLeavingParts));
}

// Lights the 2 x 2 voxels of the body in the layer `z`, where the cube has it.
void DrawBody(Frame& frame, uint8_t z) {
  if (z >= kLedsPerSide) {
    return;
  }
  frame.SetVoxel(kBodyStart, kBodyStart, z);
  frame.SetVoxel(kBodyEnd, kBodyStart, z);
  frame.SetVoxel(kBodyStart, kBodyEnd, z);
  frame.SetVoxel(kBodyEnd, kBodyEnd, z);
}

// Lights the four fins in the layer `z`, where the cube has it.
void DrawFins(Frame& frame, uint8_t z) {
  if (z >= kLedsPerSide) {
    return;
  }
  frame.SetVoxel(kFinStart, kFinStart, z);
  frame.SetVoxel(kFinEnd, kFinStart, z);
  frame.SetVoxel(kFinStart, kFinEnd, z);
  frame.SetVoxel(kFinEnd, kFinEnd, z);
}

void DrawRocket(Frame& frame, uint8_t layer) {
  for (uint_fast8_t i{0u}; i < kFinLayers; i++) {
    DrawFins(frame, static_cast<uint8_t>(layer + i));
  }
  for (uint_fast8_t i{1u}; i <= kBodyLayers; i++) {
    DrawBody(frame, static_cast<uint8_t>(layer + i));
  }
}

// The flame below the rocket, now two layers long, now three, from the ground
// up.
void DrawFlame(Frame& frame, uint8_t step) {
  constexpr uint8_t kStepsPerFlicker{4u};
  bool const is_long{(step % kStepsPerFlicker) >= (kStepsPerFlicker / 2u)};
  uint8_t const layer{LayerAt(step)};
  uint8_t const length{is_long ? kLongFlameLayers : kFlameLayers};
  for (uint_fast8_t i{0u}; i < length; i++) {
    if (i <= layer) {
      DrawBody(frame, static_cast<uint8_t>(layer - i));
    }
  }
}

// The rings about the rocket: one less with each count.
void DrawCount(Frame& frame, uint8_t step) {
  auto const rings{static_cast<uint8_t>(internal::kCounts -
                                        (step / Settings::kStepsPerCount))};
  for (uint_fast8_t i{0u}; i < rings; i++) {
    auto const z{static_cast<uint8_t>(i)};
    // Cannot fail: both corners lie within the cube.
    utl::Discard(DrawBox(frame, Voxel{0u, 0u, z},
                         Voxel{kLastCoordinate, kLastCoordinate, z},
                         BoxStyle::kEdges));
  }
}

// When the smoke is drawn, and how it spreads: the step, and the angle of the
// first puff.
struct Moment {
  uint8_t step;
  uint8_t turn;
};

// The puffs that spread from below the rocket along the ground, and lift off it
// at last.
void DrawSmoke(Frame& frame, Moment moment) {
  constexpr uint8_t kFirstDiameter{2u};
  constexpr uint8_t kStepsPerDiameter{2u};
  constexpr uint8_t kStepsOnTheGround{8u};
  static_assert((kFirstDiameter + ((kPuffSteps - 1u) / kStepsPerDiameter)) ==
                    kLastCoordinate,
                "smoke that reaches the faces");
  for (uint_fast8_t puff{0u}; puff < kPuffs; puff++) {
    // Before its start it wraps around to an age beyond its last.
    auto const age{static_cast<uint8_t>(moment.step - kIgnition - puff)};
    if (age < kPuffSteps) {
      auto const angle{
          static_cast<uint8_t>(moment.turn + (puff * kGoldenAngle))};
      auto const diameter{
          static_cast<uint8_t>(kFirstDiameter + (age / kStepsPerDiameter))};
      uint8_t const z{(age < kStepsOnTheGround) ? uint8_t{0u} : uint8_t{1u}};
      frame.SetVoxel(ToCoordinateOnACircle(Cosine(angle), diameter),
                     ToCoordinateOnACircle(Sine(angle), diameter), z);
    }
  }
}

bool IsBesideTheRocket(uint8_t coordinate) {
  return (coordinate < kFinStart) || (coordinate > kFinEnd);
}

}  // namespace

RocketLaunch::RocketLaunch(uint16_t milliseconds_per_step)
    : milliseconds_per_step_{milliseconds_per_step} {}

void RocketLaunch::Step() {
  if (IsDone()) {
    return;
  }
  if (step_ == 0u) {
    turn_ = static_cast<uint8_t>(internal::EffectRandom()());
  }
  step_++;
  if (step_ >= kAmongStars) {
    stars_.Step();
  }
}

void RocketLaunch::Draw(Frame& frame) const {
  frame.ClearVoxels();
  DrawRocket(frame, LayerAt(step_));
  if (step_ < kIgnition) {
    DrawCount(frame, step_);
    return;
  }
  DrawFlame(frame, step_);
  if (step_ < kAmongStars) {
    DrawSmoke(frame, Moment{step_, turn_});
  }
  // None until the stars are stepped.
  stars_.ForEachInCube([&frame](Voxel const& star) {
    if (IsBesideTheRocket(star.x) || IsBesideTheRocket(star.y)) {
      frame.SetVoxel(star.x, star.y, star.z);
    }
  });
}

}  // namespace ledcube
