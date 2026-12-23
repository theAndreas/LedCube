// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/effect/TurningSlices.h"

#include <Utl.h>
#include <stdint.h>
#include <utl/array.h>
#include <utl/bit.h>
#include <utl/limits.h>

#include "ledcube/Frame.h"
#include "ledcube/attributes.h"
#include "ledcube/effect/random.h"
#include "ledcube/graphics/transform.h"

namespace ledcube {
namespace {

using Settings = internal::TurningSlicesSettings;

constexpr uint8_t kCircles{kLedsPerSide / 2u};
// The steps of a quarter turn: the outer circle moves a voxel at each, along
// an edge of it.
constexpr uint8_t kTurnSteps{kLastCoordinate};
// The steps of a turn and of the rest after it.
constexpr uint16_t kStepsPerTurn{kTurnSteps + Settings::kRestSteps};
static_assert(kStepsPerTurn <= utl::numeric_limits<uint8_t>::Max(),
              "a turn and its rest counted in a byte");
constexpr uint8_t kSlicesPerAxis{kLedsPerSide / Settings::kPlanesPerSlice};
constexpr utl::array<Axis, 3u> kAxes{{Axis::kX, Axis::kY, Axis::kZ}};
constexpr uint32_t kDirections{2u};

// The voxels a quarter turn moves `circle` on: an edge of it.
constexpr uint8_t EdgeOf(uint8_t circle) {
  return static_cast<uint8_t>(kLastCoordinate - (2u * (circle - 1u)));
}

}  // namespace

namespace internal {

Slice SliceOfChance() {
  Axis const axis{
      kAxes[static_cast<uint8_t>(EffectRandom().Below(kAxes.size()))]};
  auto const slice{static_cast<uint8_t>(EffectRandom().Below(kSlicesPerAxis))};
  bool const clockwise{EffectRandom().Below(kDirections) == 0u};
  Plane const first{axis,
                    static_cast<uint8_t>(slice * Settings::kPlanesPerSlice)};
  return Slice{first, clockwise ? RotationDirection::kClockwise
                                : RotationDirection::kCounterclockwise};
}

Frame FrameOfChance() {
  Frame frame;
  for (uint_fast8_t z{0u}; z < kLedsPerSide; z++) {
    for (uint_fast8_t y{0u}; y < kLedsPerSide; y++) {
      uint8_t row{0u};
      for (uint_fast8_t x{0u}; x < kLedsPerSide; x++) {
        bool const lit{EffectRandom().Below(Settings::kLitOneIn) == 0u};
        row = utl::Bit<uint8_t>::WriteBit(row, static_cast<uint8_t>(x), lit);
      }
      frame.SetVoxelsX(static_cast<uint8_t>(y), static_cast<uint8_t>(z), row);
    }
  }
  return frame;
}

// A circle has moved as many voxels by a step as that part of its edge, the
// part rounded down: it moves at a step where that grows.
uint8_t StepsMovingOf(uint8_t circle) {
  uint8_t const edge{EdgeOf(circle)};
  uint8_t steps{0u};
  for (uint_fast8_t step{0u}; step < kTurnSteps; step++) {
    auto const before{static_cast<uint8_t>((step * edge) / kTurnSteps)};
    auto const after{static_cast<uint8_t>(((step + 1u) * edge) / kTurnSteps)};
    steps = utl::Bit<uint8_t>::WriteBit(steps, static_cast<uint8_t>(step),
                                        after > before);
  }
  return steps;
}

void TurnSliceAt(Frame& frame, Slice slice, uint8_t step) {
  for (uint_fast8_t i{0u}; i < Settings::kPlanesPerSlice; i++) {
    Plane const plane{slice.first.axis,
                      static_cast<uint8_t>(slice.first.index + i)};
    for (uint_fast8_t nth{1u}; nth <= kCircles; nth++) {
      auto const circle{static_cast<uint8_t>(nth)};
      if (utl::Bit<uint8_t>::ReadBit(StepsMovingOf(circle), step)) {
        // Cannot fail: the plane lies in the cube, and the circle is one of it.
        Discard(ShiftCircle(frame, plane, slice.direction, circle));
      }
    }
  }
}

}  // namespace internal

TurningSlices::TurningSlices(uint16_t milliseconds_per_step)
    : milliseconds_per_step_{milliseconds_per_step} {}

void TurningSlices::Step() {
  if (!started_) {
    voxels_ = internal::FrameOfChance();
    slice_ = internal::SliceOfChance();
    started_ = true;
    return;
  }
  if (step_ < kTurnSteps) {
    internal::TurnSliceAt(voxels_, slice_, step_);
  }
  step_++;
  if (step_ == kStepsPerTurn) {
    slice_ = internal::SliceOfChance();
    step_ = 0u;
  }
}

void TurningSlices::Draw(Frame& frame) const { frame = voxels_; }

}  // namespace ledcube
