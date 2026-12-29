// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/effect/Crane.h"

#include <Utl.h>
#include <stdint.h>
#include <utl/attributes.h>
#include <utl/limits.h>

#include "ledcube/Frame.h"
#include "ledcube/effect/circle.h"
#include "ledcube/effect/progress.h"
#include "ledcube/effect/small_cube.h"
#include "ledcube/graphics/draw.h"
#include "ledcube/math/sine.h"

namespace ledcube {
namespace {

using Settings = internal::CraneSettings;

constexpr uint8_t kLift{Settings::kLiftSteps};
constexpr uint8_t kLoweringStart{kLift + Settings::kTurnSteps};
constexpr uint16_t kStepsPerMove{kLoweringStart + kLift + Settings::kRestSteps};
static_assert(kStepsPerMove <= utl::numeric_limits<uint8_t>::Max(),
              "a move whose steps fit their counter");

// The mast stands on two of the columns about the axis, one of them higher.
constexpr Voxel kFootOfTheMast{3u, 3u, 0u};
constexpr Voxel kTopOfTheMast{3u, 3u, 7u};
constexpr Voxel kFootBesideIt{4u, 4u, 0u};
constexpr Voxel kTopBesideIt{4u, 4u, 6u};

// The jib lies in this layer, and how wide the circle of its short end is.
constexpr uint8_t kJib{6u};
constexpr uint8_t kShortEnd{4u};

// How high the load is lifted, and how high it is itself.
constexpr uint8_t kHighest{3u};
constexpr uint8_t kSideOfTheLoad{2u};
static_assert((kHighest + kSideOfTheLoad) < kJib, "a load below the jib");

// Rounds the height to the nearest voxel.
constexpr uint8_t kHalfALift{kLift / 2u};

// The height of the load at `step`.
uint8_t HeightAt(uint8_t step) {
  uint8_t const lifted{
      internal::StepsInto(step, internal::Movement{0u, kLift})};
  uint8_t const lowered{
      internal::StepsInto(step, internal::Movement{kLoweringStart, kLift})};
  auto const up{static_cast<uint8_t>(lifted - lowered)};
  return static_cast<uint8_t>(((up * kHighest) + kHalfALift) / kLift);
}

// The corner along an axis of a load that hangs on a rope at `rope`: on the
// side of the middle, so that it lies within the cube.
constexpr uint8_t CornerAt(uint8_t rope) {
  return (rope >= (kLedsPerSide / 2u)) ? static_cast<uint8_t>(rope - 1u) : rope;
}

// Lights the mast, and the jib that points to `angle`.
void DrawTheCrane(Frame& frame, uint8_t angle) {
  // None of them can fail: they lie within the cube.
  utl::Discard(
      DrawBox(frame, kFootOfTheMast, kTopOfTheMast, BoxStyle::kFilled));
  utl::Discard(DrawBox(frame, kFootBesideIt, kTopBesideIt, BoxStyle::kFilled));
  auto const behind{static_cast<uint8_t>(angle + kHalfTurn)};
  Voxel const short_end{ToCoordinateOnACircle(Cosine(behind), kShortEnd),
                        ToCoordinateOnACircle(Sine(behind), kShortEnd), kJib};
  utl::Discard(DrawLine(frame, short_end, internal::OnTheCircle(angle, kJib)));
}

}  // namespace

Crane::Crane(uint16_t milliseconds_per_step)
    : milliseconds_per_step_{milliseconds_per_step} {}

void Crane::Step() {
  bool const is_turning{(step_ >= kLift) && (step_ < kLoweringStart)};
  if (is_turning) {
    angle_ = static_cast<uint8_t>(angle_ + Settings::kAnglePerStep);
  }
  step_++;
  if (step_ == kStepsPerMove) {
    step_ = 0u;
  }
}

void Crane::Draw(Frame& frame) const {
  frame.ClearVoxels();
  DrawTheCrane(frame, angle_);
  uint8_t const height{HeightAt(step_)};
  auto const top{static_cast<uint8_t>(height + kSideOfTheLoad)};
  Voxel const rope{internal::OnTheCircle(angle_, top)};
  for (uint8_t z{top}; z < kJib; z++) {
    frame.SetVoxel(rope.x, rope.y, z);
  }
  Voxel const corner{CornerAt(rope.x), CornerAt(rope.y), height};
  internal::DrawSmallCube(frame, corner);
}

}  // namespace ledcube
