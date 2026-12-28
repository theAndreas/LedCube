// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/effect/Aquarium.h"

#include <Utl.h>
#include <avr/pgmspace.h>
#include <stdint.h>
#include <utl/array.h>
#include <utl/flash_span.h>

#include "ledcube/Frame.h"
#include "ledcube/effect/motion.h"
#include "ledcube/effect/random.h"
#include "ledcube/math/sine.h"

namespace ledcube {
namespace {

using Settings = internal::AquariumSettings;

// The middle of a fish keeps a voxel from the glass, for its head and its tail:
// 1 to 6, in quarters of a voxel from 1.
constexpr uint8_t kMostWay{(kLastCoordinate - 2u) *
                           internal::kQuartersPerVoxel};

// A plant: its place on the ground, its layers, and how far its sway is ahead,
// in 256ths.
struct Plant {
  uint8_t x;
  uint8_t y;
  uint8_t layers;
  uint8_t ahead;
};
constexpr uint8_t kPlants{3u};
constexpr utl::array<Plant, kPlants> kPlantTable PROGMEM{
    {{1u, 2u, 3u, 0u}, {5u, 1u, 2u, 90u}, {5u, 6u, 3u, 170u}}};

// The x of a layer of `plant` as `wave` bends it: a voxel
// aside where it is far enough.
uint8_t BentTo(Plant plant, int8_t wave) {
  constexpr int8_t kFar{48};
  if (wave > kFar) {
    return static_cast<uint8_t>(plant.x + 1u);
  }
  if (wave < -kFar) {
    return static_cast<uint8_t>(plant.x - 1u);
  }
  return plant.x;
}

// Lights `plant`: its root still, and each layer above bent to either side
// along x, behind the one below.
void DrawPlant(Frame& frame, Plant plant, uint8_t sway) {
  constexpr uint8_t kLagPerLayer{32u};
  frame.SetVoxel(plant.x, plant.y, 0u);
  for (uint_fast8_t layer{1u}; layer < plant.layers; layer++) {
    auto const phase{
        static_cast<uint8_t>(sway + plant.ahead - (layer * kLagPerLayer))};
    frame.SetVoxel(BentTo(plant, Sine(phase)), plant.y,
                   static_cast<uint8_t>(layer));
  }
}

}  // namespace

namespace internal {

void DrawFish(Frame& frame, Fish const& fish, bool tail_to_the_left) {
  auto const x{static_cast<uint8_t>(ToVoxel(fish.along.quarters) + 1u)};
  auto const y{static_cast<uint8_t>(ToVoxel(fish.across.quarters) + 1u)};
  bool const looks_up{fish.along.speed > 0};
  auto const head{static_cast<uint8_t>(looks_up ? (x + 1u) : (x - 1u))};
  auto const tail{static_cast<uint8_t>(looks_up ? (x - 1u) : (x + 1u))};
  auto const beaten{
      static_cast<uint8_t>(tail_to_the_left ? (y - 1u) : (y + 1u))};
  frame.SetVoxel(head, y, fish.z);
  frame.SetVoxel(x, y, fish.z);
  frame.SetVoxel(x, y, static_cast<uint8_t>(fish.z + 1u));
  frame.SetVoxel(tail, beaten, fish.z);
}

}  // namespace internal

Aquarium::Aquarium(uint16_t milliseconds_per_step)
    : milliseconds_per_step_{milliseconds_per_step} {}

void Aquarium::Step() {
  step_++;
  for (internal::Fish& fish : fish_) {
    internal::MoveAndBounce(fish.along, kMostWay);
    internal::MoveAndBounce(fish.across, kMostWay);
  }
  if (!internal::IsInside(bubble_)) {
    uint8_t const x{internal::DrawnBelow(kLedsPerSide)};
    uint8_t const y{internal::DrawnBelow(kLedsPerSide)};
    bubble_ = Voxel{x, y, 0u};
    bubble_held_ = 0u;
    return;
  }
  bubble_held_++;
  if (bubble_held_ == Settings::kStepsPerBubbleLayer) {
    bubble_.z++;
    bubble_held_ = 0u;
  }
}

void Aquarium::Draw(Frame& frame) const {
  constexpr uint8_t kStepsPerBeat{4u};
  bool const to_the_left{(step_ % (2u * kStepsPerBeat)) < kStepsPerBeat};
  auto const sway{static_cast<uint8_t>(step_ * Settings::kSwayPerStep)};
  frame.ClearVoxels();
  utl::flash_span<Plant> const plants{kPlantTable};
  for (uint_fast8_t plant{0u}; plant < kPlants; plant++) {
    DrawPlant(frame, plants[plant], sway);
  }
  for (internal::Fish const& fish : fish_) {
    internal::DrawFish(frame, fish, to_the_left);
  }
  if (internal::IsInside(bubble_)) {
    frame.SetVoxel(bubble_.x, bubble_.y, bubble_.z);
  }
}

}  // namespace ledcube
