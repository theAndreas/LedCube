// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/effect/DripstoneCave.h"

#include <Utl.h>
#include <avr/pgmspace.h>
#include <stdint.h>
#include <utl/array.h>
#include <utl/attributes.h>
#include <utl/flash_span.h>

#include "ledcube/Frame.h"
#include "ledcube/effect/progress.h"
#include "ledcube/graphics/draw.h"

namespace ledcube {
namespace {

using Settings = internal::DripstoneCaveSettings;

using internal::Movement;
using internal::StepsInto;

// Where the drops fall: the corners of the columns, whose tips are at the first
// voxel of these.
constexpr uint8_t kPlaces{4u};
constexpr utl::array<Voxel, kPlaces> kCorners PROGMEM{
    {{1u, 1u, 0u}, {5u, 0u, 0u}, {6u, 5u, 0u}, {1u, 5u, 0u}}};

// A stone grows by a layer with each drop, from the floor and from the ceiling
// by turns: so many drops, and they meet.
constexpr uint8_t kDrops{kLedsPerSide};
constexpr uint8_t kSlowest{Settings::kStepsPerDrop +
                           ((kPlaces - 1u) * Settings::kSlower)};
static_assert(Settings::kStepsPerDrop >=
                  (kLedsPerSide * Settings::kStepsPerLayer),
              "a drop that has fallen when the next one comes");
constexpr uint8_t kWashedWithin{kLedsPerSide * Settings::kWashSteps};
constexpr Movement kWash{Settings::kStepsPerRound - kWashedWithin,
                         kWashedWithin};
static_assert((kDrops * kSlowest) <= kWash.start,
              "columns that have met before they are washed away");

// A part of a stone at `corner`, from layer `first` to `last`.
struct Layers {
  uint8_t first;
  uint8_t last;
};

void DrawStone(Frame& frame, Voxel corner, Layers layers) {
  // Cannot fail: the stones lie within the cube.
  utl::Discard(DrawBox(frame, Voxel{corner.x, corner.y, layers.first},
                       Voxel{static_cast<uint8_t>(corner.x + 1u),
                             static_cast<uint8_t>(corner.y + 1u), layers.last},
                       BoxStyle::kFilled));
}

// How far the stone has grown from the ceiling after `landed` drops; it is as
// far from the floor, or a layer more.
constexpr uint8_t FromTheCeiling(uint8_t landed) {
  return static_cast<uint8_t>(landed / 2u);
}

// Draws the two stones at `corner` after `landed` drops, each with a tip of one
// voxel.
void DrawGrowing(Frame& frame, Voxel corner, uint8_t landed) {
  uint8_t const above{FromTheCeiling(landed)};
  auto const below{static_cast<uint8_t>(landed - above)};
  if (below > 1u) {
    DrawStone(frame, corner, Layers{0u, static_cast<uint8_t>(below - 2u)});
  }
  if (below > 0u) {
    frame.SetVoxel(corner.x, corner.y, static_cast<uint8_t>(below - 1u));
  }
  if (above > 1u) {
    DrawStone(frame, corner,
              Layers{static_cast<uint8_t>((kLedsPerSide + 1u) - above),
                     kLastCoordinate});
  }
  if (above > 0u) {
    frame.SetVoxel(corner.x, corner.y,
                   static_cast<uint8_t>(kLedsPerSide - above));
  }
}

// A drop: how many have landed before it, and the steps until it lands.
struct Drop {
  uint8_t landed;
  uint8_t left;
};

// Draws `drop` once it falls from the upper stone at `corner` to the lower one.
void DrawDrop(Frame& frame, Voxel corner, Drop drop) {
  auto const gap{static_cast<uint8_t>(kDrops - drop.landed)};
  auto const layers{
      static_cast<uint8_t>((drop.left - 1u) / Settings::kStepsPerLayer)};
  if (layers < gap) {
    auto const below{
        static_cast<uint8_t>(drop.landed - FromTheCeiling(drop.landed))};
    frame.SetVoxel(corner.x, corner.y, static_cast<uint8_t>(below + layers));
  }
}

}  // namespace

DripstoneCave::DripstoneCave(uint16_t milliseconds_per_step)
    : milliseconds_per_step_{milliseconds_per_step} {}

void DripstoneCave::Step() { step_++; }

void DripstoneCave::Draw(Frame& frame) const {
  frame.ClearVoxels();
  utl::flash_span<Voxel> const corners{kCorners};
  for (uint8_t place{0u}; place < kPlaces; place++) {
    auto const per_drop{static_cast<uint8_t>(Settings::kStepsPerDrop +
                                             (place * Settings::kSlower))};
    auto const landed{static_cast<uint8_t>(step_ / per_drop)};
    if (landed >= kDrops) {
      DrawStone(frame, corners[place], Layers{0u, kLastCoordinate});
    } else {
      DrawGrowing(frame, corners[place], landed);
      auto const left{static_cast<uint8_t>(per_drop - (step_ % per_drop))};
      DrawDrop(frame, corners[place], Drop{landed, left});
    }
  }
  auto const washed{
      static_cast<uint8_t>(StepsInto(step_, kWash) / Settings::kWashSteps)};
  for (uint8_t i{0u}; i < washed; i++) {
    // Cannot fail: the layer lies within the cube.
    utl::Discard(frame.ClearPlane(
        Plane{Axis::kZ, static_cast<uint8_t>(kLastCoordinate - i)}));
  }
}

}  // namespace ledcube
