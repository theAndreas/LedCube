// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/effect/Popcorn.h"

#include <Utl.h>
#include <stdint.h>
#include <utl/attributes.h>

#include "ledcube/Frame.h"
#include "ledcube/effect/progress.h"
#include "ledcube/graphics/draw.h"

namespace ledcube {
namespace {

using Settings = internal::PopcornSettings;

using internal::Movement;
using internal::StepsInto;

constexpr uint8_t kFlight{Settings::kFlightSteps};

// The pan: 6 voxels wide each way from this corner, its bottom on the floor,
// its edge and its handle a layer above.
constexpr Voxel kPan{0u, 1u, 0u};
constexpr uint8_t kPanWidth{6u};
constexpr Voxel kEdge{0u, 1u, 1u};
constexpr Voxel kEdgeEnd{kPanWidth - 1u, kPanWidth, 1u};
constexpr Voxel kHandle{kPanWidth, 3u, 1u};
constexpr Voxel kHandleEnd{kLastCoordinate, 3u, 1u};

// The heap within the edge: from this corner, a grain a voxel.
constexpr Voxel kHeap{1u, 2u, 1u};
constexpr uint8_t kSide{4u};
constexpr uint8_t kPerLayer{kSide * kSide};
constexpr uint8_t kLayers{3u};
constexpr uint8_t kGrains{kLayers * kPerLayer};

/*
 * The grains fill a layer in this order, as 5 has no divisor in common with 16;
 * and they pop up to this many steps late, as 3 has none with 4.
 */
constexpr uint8_t kPlacesOn{5u};
constexpr uint8_t kLateness{3u};
static_assert(kLateness <= Settings::kStepsPerGrain,
              "grains that pop one after another");

// Where a grain pops, and how much higher than its way straight on it flies.
constexpr Voxel kPops{3u, 3u, 1u};
constexpr uint8_t kArc{4u};

constexpr uint8_t kLastLanded{(kGrains * Settings::kStepsPerGrain) + kFlight};
constexpr Movement kEat{kLastLanded + Settings::kFullSteps,
                        kLayers * Settings::kEatSteps};
static_assert((kEat.start + kEat.steps) == Settings::kStepsPerRound,
              "a round as long as the counter of its steps");

// When `grain` pops.
constexpr uint8_t PopOf(uint8_t grain) {
  return static_cast<uint8_t>((grain * Settings::kStepsPerGrain) +
                              ((grain * kLateness) % kSide));
}

// Where `grain` lands on the heap.
Voxel PlaceOf(uint8_t grain) {
  auto const place{static_cast<uint8_t>((grain * kPlacesOn) % kPerLayer)};
  return Voxel{static_cast<uint8_t>(kHeap.x + (place % kSide)),
               static_cast<uint8_t>(kHeap.y + (place / kSide)),
               static_cast<uint8_t>(kHeap.z + (grain / kPerLayer))};
}

// Coordinates along an axis: where a flight begins and where it ends.
struct Way {
  uint8_t from;
  uint8_t to;
};

// The coordinate `flown` steps into a flight on `way`, straight on, rounded.
uint8_t OnTheWay(Way way, uint8_t flown) {
  constexpr uint8_t kHalf{kFlight / 2u};
  auto const left{static_cast<uint8_t>(kFlight - flown)};
  return static_cast<uint8_t>(((way.from * left) + (way.to * flown) + kHalf) /
                              kFlight);
}

void DrawFlying(Frame& frame, Voxel place, uint8_t flown) {
  // A parabola, `kArc` at the middle of the flight.
  constexpr uint8_t kArcParts{4u * kArc};
  constexpr uint16_t kFullArc{kFlight * kFlight};
  auto const arc{
      static_cast<uint16_t>((flown * (kFlight - flown)) * kArcParts)};
  auto const above{static_cast<uint8_t>(arc / kFullArc)};
  uint8_t const z{OnTheWay(Way{kPops.z, place.z}, flown)};
  frame.SetVoxel(OnTheWay(Way{kPops.x, place.x}, flown),
                 OnTheWay(Way{kPops.y, place.y}, flown),
                 static_cast<uint8_t>(z + above));
}

void DrawPan(Frame& frame) {
  // Cannot fail: the pan lies within the cube.
  utl::Discard(DrawBox(frame, kPan, Voxel{kEdgeEnd.x, kEdgeEnd.y, 0u},
                       BoxStyle::kFilled));
  utl::Discard(DrawBox(frame, kEdge, kEdgeEnd, BoxStyle::kEdges));
  utl::Discard(DrawBox(frame, kHandle, kHandleEnd, BoxStyle::kFilled));
}

}  // namespace

Popcorn::Popcorn(uint16_t milliseconds_per_step)
    : milliseconds_per_step_{milliseconds_per_step} {}

void Popcorn::Step() { step_++; }

void Popcorn::Draw(Frame& frame) const {
  frame.ClearVoxels();
  DrawPan(frame);
  auto const eaten{
      static_cast<uint8_t>(StepsInto(step_, kEat) / Settings::kEatSteps)};
  auto const top{static_cast<uint8_t>(kLayers - eaten)};
  for (uint8_t grain{0u}; grain < kGrains; grain++) {
    uint8_t const flown{StepsInto(step_, Movement{PopOf(grain), kFlight})};
    Voxel const place{PlaceOf(grain)};
    bool const is_flying{(flown > 0u) && (flown < kFlight)};
    if (is_flying) {
      DrawFlying(frame, place, flown);
    }
    bool const is_there{(flown == kFlight) && (place.z <= top)};
    if (is_there) {
      frame.SetVoxel(place.x, place.y, place.z);
    }
  }
}

}  // namespace ledcube
