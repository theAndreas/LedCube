// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/effect/Parachutist.h"

#include <Utl.h>
#include <stdint.h>
#include <utl/attributes.h>

#include "ledcube/Frame.h"
#include "ledcube/effect/progress.h"
#include "ledcube/graphics/draw.h"
#include "ledcube/math/sine.h"

namespace ledcube {
namespace {

using Settings = internal::ParachutistSettings;

using internal::Movement;
using internal::StepsInto;

constexpr Movement kFall{0u, Settings::kFallSteps};
constexpr Movement kOpen{kFall.steps, Settings::kOpenSteps};
constexpr Movement kSway{kOpen.start + kOpen.steps, Settings::kSwaySteps};
constexpr Movement kGround{kSway.start + kSway.steps, Settings::kGroundSteps};
static_assert(((Settings::kSwaySteps * Settings::kSwayPerStep) %
               (2u * kHalfTurn)) == 0u,
              "a parachutist who hangs in the middle at the end");

// The parachutist: 2 voxels wide and high, the arms up beside that; in the air
// in this layer, on the ground a layer lower.
constexpr uint8_t kLowest{2u};
constexpr uint8_t kLeft{3u};
constexpr uint8_t kRow{3u};

// The parachute, by its radii in half voxels, and the layer of its edge in the
// air; its crown is a layer above.
constexpr uint8_t kRadius{8u};
constexpr uint8_t kCrownSmaller{3u};
constexpr uint8_t kEdge{6u};

// The streaks of the air are 2 voxels high.
constexpr uint8_t kStreaks{4u};
constexpr uint8_t kStreakLength{2u};
constexpr uint8_t kBetweenStreaks{3u};

void DrawAir(Frame& frame, uint8_t passed) {
  for (uint8_t streak{0u}; streak < kStreaks; streak++) {
    bool const is_right{(streak % 2u) != 0u};
    bool const is_back{(streak / 2u) != 0u};
    uint8_t const x{is_right ? kLastCoordinate : uint8_t{0u}};
    uint8_t const y{is_back ? kLastCoordinate : uint8_t{0u}};
    for (uint8_t up{0u}; up < kStreakLength; up++) {
      auto const z{static_cast<uint8_t>(
          (passed + (streak * kBetweenStreaks) + up) % kLedsPerSide)};
      frame.SetVoxel(x, y, z);
    }
  }
}

// Where the parachutist is: the first of the two columns, and the lowest layer.
struct Position {
  uint8_t x;
  uint8_t z;
};

void DrawBody(Frame& frame, Position position) {
  auto const shoulders{static_cast<uint8_t>(position.z + 1u)};
  for (uint8_t const z : {position.z, shoulders}) {
    frame.SetVoxel(position.x, kRow, z);
    frame.SetVoxel(static_cast<uint8_t>(position.x + 1u), kRow, z);
  }
  frame.SetVoxel(static_cast<uint8_t>(position.x - 1u), kRow, shoulders);
  frame.SetVoxel(static_cast<uint8_t>(position.x + 2u), kRow, shoulders);
}

// Draws the parachute of `radius` with its edge in layer `edge`, and its lines
// to the shoulders of the parachutist.
void DrawParachute(Frame& frame, Position position, uint8_t radius) {
  auto const edge{static_cast<uint8_t>(position.z + (kEdge - kLowest))};
  // Cannot fail: the parachute lies within the cube.
  utl::Discard(
      DrawCircle(frame, Plane{Axis::kZ, edge}, radius, CircleStyle::kRing));
  if (radius > kCrownSmaller) {
    utl::Discard(DrawCircle(
        frame, Plane{Axis::kZ, static_cast<uint8_t>(edge + 1u)},
        static_cast<uint8_t>(radius - kCrownSmaller), CircleStyle::kFilled));
  }
  // The edge of the ring in the parachutist's row.
  uint8_t const inside{static_cast<uint8_t>((kLedsPerSide - radius) / 2)};
  auto const outside{static_cast<uint8_t>(kLastCoordinate - inside)};
  auto const hands{static_cast<uint8_t>(position.z + 2u)};
  utl::Discard(
      DrawLine(frame, Voxel{static_cast<uint8_t>(position.x - 1u), kRow, hands},
               Voxel{inside, kRow, edge}));
  utl::Discard(
      DrawLine(frame, Voxel{static_cast<uint8_t>(position.x + 2u), kRow, hands},
               Voxel{outside, kRow, edge}));
}

}  // namespace

Parachutist::Parachutist(uint16_t milliseconds_per_step)
    : milliseconds_per_step_{milliseconds_per_step} {}

void Parachutist::Step() { step_++; }

void Parachutist::Draw(Frame& frame) const {
  frame.ClearVoxels();
  bool const is_down{step_ >= kGround.start};
  if (is_down) {
    // Cannot fail: the ground lies within the cube.
    utl::Discard(frame.SetPlane(Plane{Axis::kZ, 0u}));
  } else {
    auto const fast{static_cast<uint8_t>(StepsInto(step_, kFall) /
                                         Settings::kFastAirSteps)};
    auto const slow{static_cast<uint8_t>(
        internal::StepsSinceStartOf(kOpen, step_) / Settings::kSlowAirSteps)};
    DrawAir(frame, static_cast<uint8_t>(fast + slow));
  }
  uint8_t const swayed{StepsInto(step_, kSway)};
  auto const angle{static_cast<uint8_t>(swayed * Settings::kSwayPerStep)};
  Position const position{
      static_cast<uint8_t>(internal::Swung(kLeft, 1u, Sine(angle))),
      is_down ? uint8_t{kLowest - 1u} : kLowest};
  DrawBody(frame, position);
  uint8_t const opened{StepsInto(step_, kOpen)};
  uint8_t const folded{StepsInto(step_, kGround)};
  auto const radius{static_cast<uint8_t>(((opened * kRadius) / kOpen.steps) -
                                         ((folded * kRadius) / kGround.steps))};
  if (radius > 1u) {
    DrawParachute(frame, position, radius);
  }
}

}  // namespace ledcube
