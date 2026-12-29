// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/effect/Spider.h"

#include <Utl.h>
#include <stdint.h>
#include <utl/limits.h>

#include "ledcube/Frame.h"
#include "ledcube/effect/progress.h"
#include "ledcube/effect/small_cube.h"

namespace ledcube {
namespace {

using Settings = internal::SpiderSettings;

constexpr uint8_t kClimb{Settings::kClimbSteps};
constexpr uint8_t kClimbStart{kClimb + Settings::kWaitSteps};
constexpr uint16_t kStepsPerRound{(kClimb + Settings::kWaitSteps) * 2u};
static_assert(kStepsPerRound <= utl::numeric_limits<uint8_t>::Max(),
              "a round whose steps fit their counter");

// The corner of its body, 2 x 2 x 2 voxels, and how high it hangs at the most.
constexpr uint8_t kBody{3u};
constexpr uint8_t kSideOfTheBody{2u};
constexpr uint8_t kHighest{5u};
static_assert((kClimb * kHighest) <= utl::numeric_limits<uint8_t>::Max(),
              "a way that fits 8 bits");

// Rounds the height to the nearest voxel.
constexpr uint8_t kHalfAClimb{kClimb / 2u};

// The steps of the way between two kicks of a leg.
constexpr uint8_t kWayPerKick{3u};

// Where the knees and the feet are along an axis, on the two sides.
constexpr uint8_t kLowKnee{2u};
constexpr uint8_t kLowFoot{1u};

// How far it is let down at `step`, 0 to kClimb.
uint8_t WayDownAt(uint8_t step) {
  uint8_t const down{internal::StepsInto(step, internal::Movement{0u, kClimb})};
  uint8_t const up{
      internal::StepsInto(step, internal::Movement{kClimbStart, kClimb})};
  return static_cast<uint8_t>(down - up);
}

// The other side's place along an axis for one of a `low` side.
constexpr uint8_t Mirrored(uint8_t low, bool is_mirrored) {
  return is_mirrored ? static_cast<uint8_t>(kLastCoordinate - low) : low;
}

// A corner of the body: whether it is on the far side along x and along y.
struct Corner {
  bool is_far_x;
  bool is_far_y;
};

/*
 * Lights the two legs at `corner`: a knee at the height `z`, and from it a foot
 * along x and one along y, of which one is as high as the knee and the other
 * below it, by turns with each kick.
 */
void DrawLegs(Frame& frame, Corner corner, uint8_t z, bool is_odd_kick) {
  uint8_t const knee_x{Mirrored(kLowKnee, corner.is_far_x)};
  uint8_t const knee_y{Mirrored(kLowKnee, corner.is_far_y)};
  uint8_t const foot_x{Mirrored(kLowFoot, corner.is_far_x)};
  uint8_t const foot_y{Mirrored(kLowFoot, corner.is_far_y)};
  // Legs on opposite corners kick together, those beside them in turn.
  bool const is_opposite{corner.is_far_x == corner.is_far_y};
  bool const is_x_up{is_opposite == is_odd_kick};
  auto const below{static_cast<uint8_t>(z - 1u)};
  frame.SetVoxel(knee_x, knee_y, z);
  frame.SetVoxel(foot_x, knee_y, is_x_up ? z : below);
  frame.SetVoxel(knee_x, foot_y, is_x_up ? below : z);
}

}  // namespace

Spider::Spider(uint16_t milliseconds_per_step)
    : milliseconds_per_step_{milliseconds_per_step} {}

void Spider::Step() {
  step_++;
  if (step_ == kStepsPerRound) {
    step_ = 0u;
  }
}

void Spider::Draw(Frame& frame) const {
  frame.ClearVoxels();
  uint8_t const way{WayDownAt(step_)};
  auto const down{
      static_cast<uint8_t>(((way * kHighest) + kHalfAClimb) / kClimb)};
  auto const height{static_cast<uint8_t>(kHighest - down)};
  internal::DrawSmallCube(frame, Voxel{kBody, kBody, height});
  auto const top{static_cast<uint8_t>(height + kSideOfTheBody)};
  for (uint8_t z{top}; z < kLedsPerSide; z++) {
    frame.SetVoxel(kBody, kBody, z);
  }
  // The way stands still while it waits, and with it the legs.
  bool const is_odd_kick{((way / kWayPerKick) % 2u) != 0u};
  auto const knees{static_cast<uint8_t>(height + 1u)};
  DrawLegs(frame, Corner{false, false}, knees, is_odd_kick);
  DrawLegs(frame, Corner{false, true}, knees, is_odd_kick);
  DrawLegs(frame, Corner{true, false}, knees, is_odd_kick);
  DrawLegs(frame, Corner{true, true}, knees, is_odd_kick);
}

}  // namespace ledcube
