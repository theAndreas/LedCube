// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/effect/RollingCube.h"

#include <Utl.h>
#include <stdint.h>
#include <utl/attributes.h>
#include <utl/limits.h>

#include "ledcube/Frame.h"
#include "ledcube/effect/progress.h"
#include "ledcube/effect/random.h"
#include "ledcube/graphics/draw.h"
#include "ledcube/math/distance.h"
#include "ledcube/math/sine.h"
#include "ledcube/math/turn.h"

namespace ledcube {
namespace {

using Settings = internal::RollingCubeSettings;

constexpr uint8_t kSide{kLedsPerSide / 2u};
constexpr uint8_t kStepsPerRoll{Settings::kRollSteps + Settings::kRestSteps};

// Places are in eighths of half a voxel, fine enough to turn them: the farthest
// is 15 * 8, 120, within what Turned() takes.
constexpr int16_t kParts{8};
constexpr int16_t kSideInParts{2 * kSide * kParts};

// How far it has tipped at `step`: by the square of the time, as it falls.
uint8_t AngleAt(uint8_t step) {
  uint8_t const rolled{
      internal::StepsInto(step, internal::Movement{0u, Settings::kRollSteps})};
  auto const squared{static_cast<uint16_t>(rolled * rolled)};
  constexpr uint16_t kWhole{Settings::kRollSteps * Settings::kRollSteps};
  static_assert(kWhole <= (utl::numeric_limits<uint16_t>::Max() / kQuarterTurn),
                "an angle within 16 bits on its way (T-19)");
  return static_cast<uint8_t>((squared * kQuarterTurn) / kWhole);
}

/*
 * Whether the voxel lies within the cube tipped by `angle` over the edge at the
 * middle of the floor. `place` is seen from that edge: u toward where the cube
 * rolls, v upward. Turned back by the angle, the cube lies at u below 0.
 */
bool IsWithinTheCube(internal::PlanePoint place, uint8_t angle) {
  internal::PlanePoint const back{internal::Turned(place, angle)};
  bool const is_along{(back.u >= -kSideInParts) && (back.u <= 0)};
  bool const is_up{(back.v >= 0) && (back.v <= kSideInParts)};
  return is_along && is_up;
}

// The other half of the floor along an axis than that from `corner` on.
uint8_t Beyond(uint8_t corner) { return static_cast<uint8_t>(kSide - corner); }

// Lights the row across the way the cube rolls, as wide as the cube, from
// `start` on.
void DrawRow(Frame& frame, Voxel start, bool is_along_x) {
  constexpr uint8_t kReach{kSide - 1u};
  Voxel end{start};
  uint8_t& across{is_along_x ? end.y : end.x};
  across = static_cast<uint8_t>(across + kReach);
  // Cannot fail: the cube lies within one half of the floor across its way.
  utl::Discard(DrawBox(frame, start, end, BoxStyle::kFilled));
}

}  // namespace

RollingCube::RollingCube(uint16_t milliseconds_per_step)
    : milliseconds_per_step_{milliseconds_per_step} {}

void RollingCube::Step() {
  step_++;
  if (step_ == kStepsPerRoll) {
    uint8_t& along{is_along_x_ ? corner_.x : corner_.y};
    along = Beyond(along);
    is_along_x_ = internal::HappensOneIn(2u);
    step_ = 0u;
  }
}

void RollingCube::Draw(Frame& frame) const {
  frame.ClearVoxels();
  uint8_t const angle{AngleAt(step_)};
  bool const is_upward{(is_along_x_ ? corner_.x : corner_.y) == 0u};
  for (uint_fast8_t i{0u}; i < kLedsPerSide; i++) {
    auto const along{static_cast<uint8_t>(i)};
    int8_t const from_the_edge{internal::HalfVoxelsFromCenter(along)};
    auto const u{static_cast<int16_t>(
        (is_upward ? from_the_edge : -from_the_edge) * kParts)};
    for (uint_fast8_t z{0u}; z < kLedsPerSide; z++) {
      auto const v{
          static_cast<int16_t>(((2 * static_cast<int16_t>(z)) + 1) * kParts)};
      if (IsWithinTheCube(internal::PlanePoint{u, v}, angle)) {
        Voxel start{corner_.x, corner_.y, static_cast<uint8_t>(z)};
        (is_along_x_ ? start.x : start.y) = along;
        DrawRow(frame, start, is_along_x_);
      }
    }
  }
}

}  // namespace ledcube
