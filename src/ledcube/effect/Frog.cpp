// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/effect/Frog.h"

#include <Utl.h>
#include <stdint.h>
#include <utl/attributes.h>
#include <utl/min_max.h>

#include "ledcube/Frame.h"
#include "ledcube/effect/circle.h"
#include "ledcube/effect/progress.h"
#include "ledcube/graphics/draw.h"
#include "ledcube/graphics/transform.h"
#include "ledcube/math/sine.h"

namespace ledcube {
namespace {

using Settings = internal::FrogSettings;

using internal::Movement;
using internal::StepsInto;

constexpr uint8_t kLeaves{4u};
constexpr uint8_t kSit{Settings::kSitSteps};
constexpr uint8_t kLeap{Settings::kLeapSteps};
constexpr uint8_t kPerLeaf{kSit + kLeap};
constexpr uint8_t kRound{kLeaves * kPerLeaf};

// The tongue goes out by a voxel a step to the fly, and comes back with it.
constexpr uint8_t kTongue{4u};
constexpr Movement kTongueOut{kRound + Settings::kLurkSteps, kTongue};
constexpr Movement kTongueIn{kTongueOut.start + kTongue, kTongue};
constexpr uint8_t kSteps{kTongueIn.start + kTongue + Settings::kSwallowSteps};
static_assert((kRound + Settings::kLurkSteps + (2u * kTongue) +
               Settings::kSwallowSteps) <= UINT8_MAX,
              "a round that its counter counts");
constexpr uint16_t kWholeTurn{2u * kHalfTurn};
static_assert(((kRound * Settings::kFlyPerStep) % kWholeTurn) == 0u,
              "a fly that is where the tongue reaches at the end of a round");

// The leaves are 3 voxels wide, in the corners of the pond. The frog leaps from
// the one at 0, 0 along x, this far; the cube is turned for the others.
constexpr uint8_t kLeafEnd{2u};
constexpr uint8_t kWay{kLastCoordinate - kLeafEnd};
constexpr uint8_t kLeapHeight{2u};
constexpr uint8_t kArcParts{4u * kLeapHeight};

// The frog's mouth where it lurks, and the fly, on its circle at this angle, in
// one layer or the next.
constexpr Voxel kMouth{3u, 1u, 2u};
constexpr uint8_t kFlyLurkedFor{224u};
constexpr uint8_t kFlyLayer{5u};
constexpr uint8_t kFlapSteps{4u};
static_assert((kRound % (2u * kFlapSteps)) == 0u,
              "a fly in its lower layer at the end of a round");

void DrawLeaves(Frame& frame) {
  constexpr uint8_t kFar{kLastCoordinate - kLeafEnd};
  for (uint8_t const x : {uint8_t{0u}, kFar}) {
    for (uint8_t const y : {uint8_t{0u}, kFar}) {
      Voxel const end{static_cast<uint8_t>(x + kLeafEnd),
                      static_cast<uint8_t>(y + kLeafEnd), 0u};
      // Cannot fail: the leaves lie within the cube.
      utl::Discard(DrawBox(frame, Voxel{x, y, 0u}, end, BoxStyle::kFilled));
    }
  }
}

// Draws the frog on the leaf at 0, 0, or `leapt` steps into its leap along x.
void DrawFrog(Frame& frame, uint8_t leapt) {
  constexpr uint8_t kHalf{kLeap / 2u};
  auto const along{static_cast<uint8_t>(((leapt * kWay) + kHalf) / kLeap)};
  // A parabola, `kLeapHeight` at the middle of the leap.
  auto const arc{static_cast<uint16_t>((leapt * (kLeap - leapt)) * kArcParts)};
  constexpr uint16_t kFullArc{kLeap * kLeap};
  auto const up{static_cast<uint8_t>((arc + (kFullArc / 2u)) / kFullArc)};
  auto const z{static_cast<uint8_t>(up + 1u)};
  bool const leaps{leapt != 0u};
  // The body, and the eyes on it, ahead.
  auto const front{static_cast<uint8_t>(along + 2u)};
  utl::Discard(DrawBox(frame, Voxel{static_cast<uint8_t>(along + 1u), 0u, z},
                       Voxel{front, 2u, z}, BoxStyle::kFilled));
  frame.SetVoxel(front, 0u, static_cast<uint8_t>(z + 1u));
  frame.SetVoxel(front, 2u, static_cast<uint8_t>(z + 1u));
  // The hind legs: beside the body where it sits, stretched out where it leaps.
  auto const foot{static_cast<uint8_t>(leaps ? (z - 1u) : z)};
  frame.SetVoxel(along, 0u, foot);
  frame.SetVoxel(along, 2u, foot);
}

// Draws the fly on its way round the pond, until the tongue has it.
void DrawFlyAndTongue(Frame& frame, uint8_t step) {
  uint8_t const out{StepsInto(step, kTongueOut)};
  uint8_t const in{StepsInto(step, kTongueIn)};
  uint8_t const flown{utl::Min(step, kRound)};
  auto const angle{
      static_cast<uint8_t>(kFlyLurkedFor - (flown * Settings::kFlyPerStep))};
  bool const is_high{((step / kFlapSteps) % 2u) != 0u};
  bool const flaps{is_high && (step < kTongueOut.start)};
  auto const layer{static_cast<uint8_t>(kFlyLayer + (flaps ? 1u : 0u))};
  Voxel const fly{internal::OnTheCircle(angle, layer)};
  if (step < kTongueIn.start) {
    frame.SetVoxel(fly.x, fly.y, fly.z);
  }
  // It goes aslant, by a voxel along x and one up.
  auto const reach{static_cast<uint8_t>(out - in)};
  for (uint8_t i{0u}; i < reach; i++) {
    frame.SetVoxel(static_cast<uint8_t>(kMouth.x + i), kMouth.y,
                   static_cast<uint8_t>(kMouth.z + i));
  }
}

}  // namespace

Frog::Frog(uint16_t milliseconds_per_step)
    : milliseconds_per_step_{milliseconds_per_step} {}

void Frog::Step() {
  step_++;
  if (step_ == kSteps) {
    step_ = 0u;
  }
}

void Frog::Draw(Frame& frame) const {
  frame.ClearVoxels();
  DrawLeaves(frame);
  auto const leaf{static_cast<uint8_t>(step_ / kPerLeaf)};
  bool const is_on_its_round{step_ < kRound};
  auto const on_the_leaf{static_cast<uint8_t>(step_ % kPerLeaf)};
  DrawFrog(frame, is_on_its_round
                      ? StepsInto(on_the_leaf, Movement{kSit, kLeap})
                      : uint8_t{0u});
  // From leaf to leaf by a quarter turn, after the round by a whole one.
  for (uint8_t i{0u}; i < leaf; i++) {
    // Cannot fail: the axis is one of the cube's.
    utl::Discard(Rotate(frame, Axis::kZ, RotationDirection::kClockwise));
  }
  DrawFlyAndTongue(frame, step_);
}

}  // namespace ledcube
