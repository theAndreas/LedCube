// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/effect/Seesaw.h"

#include <Utl.h>
#include <stdint.h>
#include <utl/attributes.h>

#include "ledcube/Frame.h"
#include "ledcube/effect/progress.h"
#include "ledcube/graphics/draw.h"

namespace ledcube {
namespace {

using Settings = internal::SeesawSettings;

using internal::Movement;
using internal::StepsInto;

constexpr Movement kTip{0u, Settings::kTipSteps};
constexpr Movement kFlight{kTip.steps, Settings::kFlightSteps};
constexpr uint8_t kThrow{kFlight.start + kFlight.steps};
constexpr uint8_t kThrows{2u};
constexpr uint8_t kRound{kThrows * kThrow};

// The plank lies in layer 1, its ends, 2 voxels long, a layer lower and higher
// where it is tipped; it rests on the pivot below its middle.
constexpr uint8_t kFront{2u};
constexpr uint8_t kBack{5u};
constexpr uint8_t kLevel{1u};
constexpr uint8_t kTilt{2u * kLevel};
constexpr uint8_t kEnd{2u};
constexpr uint8_t kPivot{3u};
constexpr uint8_t kPivotEnd{4u};

// The weights lie in the middle of the plank's width, and fly this much higher
// than its raised end.
constexpr uint8_t kSide{3u};
constexpr uint8_t kArc{3u};
static_assert((kTilt + 2u + kArc) == kLastCoordinate,
              "a weight that flies up to the top of the cube");

// The first of the 2 columns along x of an end: the one at x 0 or at x 6.
constexpr uint8_t ColumnOf(bool is_right) {
  return is_right ? uint8_t{kLedsPerSide - kEnd} : uint8_t{0u};
}

// An end of the plank: its first column and its layer.
struct End {
  uint8_t x;
  uint8_t z;
};

void DrawEnd(Frame& frame, End end) {
  // Cannot fail: the ends lie within the cube.
  utl::Discard(DrawBox(frame, Voxel{end.x, kFront, end.z},
                       Voxel{static_cast<uint8_t>(end.x + 1u), kBack, end.z},
                       BoxStyle::kFilled));
}

// Draws a weight `above` its end of the plank.
void DrawWeight(Frame& frame, End end, uint8_t above) {
  auto const z{static_cast<uint8_t>(end.z + 1u + above)};
  // Cannot fail: a weight flies up to the top of the cube at most.
  utl::Discard(DrawBox(frame, Voxel{end.x, kSide, z},
                       Voxel{static_cast<uint8_t>(end.x + 1u), kSide + 1u,
                             static_cast<uint8_t>(z + 1u)},
                       BoxStyle::kFilled));
}

void DrawMiddle(Frame& frame) {
  // Cannot fail: the plank and its pivot lie within the cube.
  utl::Discard(DrawBox(frame, Voxel{kEnd, kFront, kLevel},
                       Voxel{kLastCoordinate - kEnd, kBack, kLevel},
                       BoxStyle::kFilled));
  utl::Discard(DrawBox(frame, Voxel{kPivot, kFront, 0u},
                       Voxel{kPivotEnd, kBack, 0u}, BoxStyle::kFilled));
}

// How high a weight is above the raised end of the plank, `flown` steps after
// it was thrown: a parabola, `kArc` at its middle, rounded.
uint8_t ArcAt(uint8_t flown) {
  constexpr uint8_t kArcParts{4u * kArc};
  constexpr uint16_t kFullArc{kFlight.steps * kFlight.steps};
  auto const arc{
      static_cast<uint16_t>((flown * (kFlight.steps - flown)) * kArcParts)};
  return static_cast<uint8_t>((arc + (kFullArc / 2u)) / kFullArc);
}

}  // namespace

Seesaw::Seesaw(uint16_t milliseconds_per_step)
    : milliseconds_per_step_{milliseconds_per_step} {}

void Seesaw::Step() {
  step_++;
  if (step_ == kRound) {
    step_ = 0u;
  }
}

void Seesaw::Draw(Frame& frame) const {
  frame.ClearVoxels();
  DrawMiddle(frame);
  // The weight that lands presses its end down, and the other one is thrown.
  bool const lands_right{step_ >= kThrow};
  auto const step{static_cast<uint8_t>(step_ % kThrow)};
  auto const tipped{
      static_cast<uint8_t>((StepsInto(step, kTip) * kTilt) / kTip.steps)};
  End const pressed{ColumnOf(lands_right),
                    static_cast<uint8_t>(kTilt - tipped)};
  End const raised{ColumnOf(!lands_right), tipped};
  DrawEnd(frame, pressed);
  DrawEnd(frame, raised);
  DrawWeight(frame, pressed, 0u);
  DrawWeight(frame, raised, ArcAt(StepsInto(step, kFlight)));
}

}  // namespace ledcube
