// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/effect/Staircase.h"

#include <Utl.h>
#include <stdint.h>
#include <utl/attributes.h>
#include <utl/limits.h>

#include "ledcube/Frame.h"
#include "ledcube/graphics/draw.h"

namespace ledcube {
namespace {

using Settings = internal::StaircaseSettings;

constexpr uint8_t kHop{Settings::kHopSteps};

// The stairs, 2 voxels long each, one lower than the other; a ball comes from
// one more above them, and leaves over one more below.
constexpr uint8_t kStairs{4u};
constexpr uint8_t kStairLength{2u};
constexpr uint8_t kHops{kStairs + 1u};
constexpr uint16_t kStepsPerBall{kHops * kHop};
static_assert((2u * kStepsPerBall) <= utl::numeric_limits<uint8_t>::Max(),
              "balls whose steps fit their counter");

// A ball is 2 x 2 x 2 voxels: where the two are along y.
constexpr uint8_t kSideOfABall{2u};
constexpr uint8_t kNearBall{1u};
constexpr uint8_t kFarBall{5u};

// Lights the stairs, solid down to the floor.
void DrawTheStairs(Frame& frame) {
  for (uint8_t stair{0u}; stair < kStairs; stair++) {
    auto const from{static_cast<uint8_t>(stair * kStairLength)};
    auto const to{static_cast<uint8_t>(from + (kStairLength - 1u))};
    auto const top{static_cast<uint8_t>(kStairs - 1u - stair)};
    // Cannot fail: the stairs lie within the cube.
    utl::Discard(DrawBox(frame, Voxel{from, 0u, 0u},
                         Voxel{to, kLastCoordinate, top}, BoxStyle::kFilled));
  }
}

// A ball: the first of its two rows along y, and the steps since it came.
struct Ball {
  uint8_t y;
  uint8_t step;
};

// Lights `ball`, as far as it lies within the cube.
void DrawBall(Frame& frame, Ball ball) {
  auto const hop{static_cast<uint8_t>(ball.step / kHop)};
  auto const into{static_cast<uint8_t>(ball.step % kHop)};
  auto const along{static_cast<uint8_t>((into * kStairLength) / kHop)};
  // A voxel up on the way, but at the start of a hop and at its end, over the
  // edge: with the next hop it has come down to the next stair.
  bool const is_up{(into > 0u) && (into < (kHop - 1u))};
  auto const stair{static_cast<uint8_t>(kHops - hop)};
  auto const bottom{static_cast<uint8_t>(stair + (is_up ? 1u : 0u))};
  // From 2 voxels before the cube on: x is that much more than its place.
  auto const from{static_cast<uint8_t>((hop * kStairLength) + along)};
  for (uint8_t dx{0u}; dx < kSideOfABall; dx++) {
    auto const ahead{static_cast<uint8_t>(from + dx)};
    auto const x{static_cast<uint8_t>(ahead - kStairLength)};
    bool const is_within{(ahead >= kStairLength) && (x < kLedsPerSide)};
    for (uint8_t dz{0u}; is_within && (dz < kSideOfABall); dz++) {
      auto const z{static_cast<uint8_t>(bottom + dz)};
      frame.SetVoxel(x, ball.y, z);
      frame.SetVoxel(x, static_cast<uint8_t>(ball.y + 1u), z);
    }
  }
}

}  // namespace

Staircase::Staircase(uint16_t milliseconds_per_step)
    : milliseconds_per_step_{milliseconds_per_step} {}

void Staircase::Step() {
  step_++;
  if (step_ == kStepsPerBall) {
    step_ = 0u;
  }
}

void Staircase::Draw(Frame& frame) const {
  frame.ClearVoxels();
  DrawTheStairs(frame);
  constexpr uint8_t kHalfway{kStepsPerBall / 2u};
  uint8_t const other{(step_ < kHalfway)
                          ? static_cast<uint8_t>(step_ + kHalfway)
                          : static_cast<uint8_t>(step_ - kHalfway)};
  DrawBall(frame, Ball{kNearBall, step_});
  DrawBall(frame, Ball{kFarBall, other});
}

}  // namespace ledcube
