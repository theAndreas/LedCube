// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/effect/Carousel.h"

#include <Utl.h>
#include <stdint.h>
#include <utl/attributes.h>

#include "ledcube/Frame.h"
#include "ledcube/effect/circle.h"
#include "ledcube/graphics/draw.h"
#include "ledcube/math/sine.h"

namespace ledcube {
namespace {

using Settings = internal::CarouselSettings;

constexpr uint8_t kHorses{4u};
constexpr uint8_t kAnglePerHorse{(2u * kHalfTurn) / kHorses};
// From the tail of a horse to its head, so that they lie two voxels apart at
// the most and never on the same one.
constexpr uint8_t kAngleOfAHorse{20u};

// How far a horse rises from the floor.
constexpr uint8_t kLeap{3u};

/*
 * The mast on the four columns about the axis, up to the roof, whose top is
 * smaller than its rim. The radii are in half voxels, as DrawCircle() takes
 * them.
 */
constexpr Voxel kFootOfTheMast{3u, 3u, 0u};
constexpr Voxel kTopOfTheMast{4u, 4u, 6u};
constexpr Plane kRim{Axis::kZ, 6u};
constexpr uint8_t kRadiusOfTheRim{8u};
constexpr Plane kTop{Axis::kZ, 7u};
constexpr uint8_t kRadiusOfTheTop{6u};

// The height of a horse, 0 to kLeap, at `angle` of its leap.
uint8_t HeightAt(uint8_t angle) {
  auto const above_the_lowest{
      static_cast<int16_t>(Sine(angle) + internal::kWavePeak)};
  return static_cast<uint8_t>(
      ((above_the_lowest * kLeap) + internal::kWavePeak) /
      internal::kWaveRange);
}

// Lights the two voxels one above the other from `foot` on.
void DrawHalfAHorse(Frame& frame, Voxel foot) {
  frame.SetVoxel(foot.x, foot.y, foot.z);
  frame.SetVoxel(foot.x, foot.y, static_cast<uint8_t>(foot.z + 1u));
}

// Draws what stands still: the mast and the roof.
void DrawTheHouse(Frame& frame) {
  // None of them can fail: they lie within the cube.
  utl::Discard(
      DrawBox(frame, kFootOfTheMast, kTopOfTheMast, BoxStyle::kFilled));
  utl::Discard(DrawCircle(frame, kRim, kRadiusOfTheRim, CircleStyle::kRing));
  utl::Discard(DrawCircle(frame, kTop, kRadiusOfTheTop, CircleStyle::kFilled));
}

}  // namespace

Carousel::Carousel(uint16_t milliseconds_per_step)
    : milliseconds_per_step_{milliseconds_per_step} {}

void Carousel::Step() {
  angle_ = static_cast<uint8_t>(angle_ + Settings::kAnglePerStep);
}

void Carousel::Draw(Frame& frame) const {
  frame.ClearVoxels();
  DrawTheHouse(frame);
  auto const leap{static_cast<uint8_t>(angle_ * Settings::kLeapsPerRound)};
  for (uint_fast8_t horse{0u}; horse < kHorses; horse++) {
    // Every other horse sinks while the others rise.
    auto const behind{static_cast<uint8_t>(horse * kHalfTurn)};
    uint8_t const z{HeightAt(static_cast<uint8_t>(leap + behind))};
    auto const tail{static_cast<uint8_t>(angle_ + (horse * kAnglePerHorse))};
    auto const head{static_cast<uint8_t>(tail + kAngleOfAHorse)};
    DrawHalfAHorse(frame, internal::OnTheCircle(tail, z));
    DrawHalfAHorse(frame, internal::OnTheCircle(head, z));
  }
}

}  // namespace ledcube
