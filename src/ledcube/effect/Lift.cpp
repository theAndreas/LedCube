// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/effect/Lift.h"

#include <Utl.h>
#include <stdint.h>
#include <utl/attributes.h>

#include "ledcube/Frame.h"
#include "ledcube/effect/progress.h"
#include "ledcube/graphics/draw.h"

namespace ledcube {
namespace {

using Settings = internal::LiftSettings;

using internal::Movement;
using internal::StepsInto;

// The stops of a round: up over the three floors, and down over the middle one.
constexpr uint8_t kStops{4u};
constexpr uint8_t kStepsPerStop{Settings::kStepsPerRound / kStops};

// What happens at a stop, in its steps.
constexpr Movement kOut{Settings::kDoorSteps, Settings::kWalkSteps};
constexpr Movement kIn{kOut.start + kOut.steps, Settings::kWalkSteps};
constexpr Movement kRide{kIn.start + kIn.steps + Settings::kDoorSteps,
                         Settings::kRideSteps};
static_assert((kRide.start + kRide.steps) == kStepsPerStop,
              "a round as long as the counter of its steps");

// The door is dark while it is more than half open.
constexpr uint8_t kOpened{Settings::kDoorSteps / 2u};
constexpr uint8_t kClosed{kIn.start + kIn.steps + kOpened};

// The floors reach from x 0 to the cabin, as wide as that, their outline alone,
// so that the cabin is seen; a floor lies 3 layers above another.
constexpr uint8_t kFloors{3u};
constexpr uint8_t kLayersPerFloor{3u};
constexpr uint8_t kFloorEnd{3u};

// The cabin: from this corner 4 voxels wide each way and 2 high, its bottom
// level with the floor. Its door is in the middle of the side to the floors.
constexpr uint8_t kCabinX{4u};
constexpr uint8_t kCabinY{2u};
constexpr uint8_t kCabinEndY{5u};
constexpr uint8_t kDoor{3u};
constexpr uint8_t kCable{6u};

// Where a passenger stands in the cabin.
constexpr uint8_t kPlace{5u};

// The floor of `stop`: 0, 1, 2, and 1 on the way down.
constexpr uint8_t FloorOf(uint8_t stop) {
  return (stop < kFloors) ? stop : uint8_t{1u};
}

// The passengers of a stop stand in one row of the door or the other by turns,
// so that who walked in at a stop walks out at the next.
constexpr uint8_t RowOf(uint8_t stop) {
  return static_cast<uint8_t>(kDoor + (stop % 2u));
}

constexpr uint8_t LayerOf(uint8_t stop) {
  return static_cast<uint8_t>(FloorOf(stop) * kLayersPerFloor);
}

void DrawFloors(Frame& frame) {
  for (uint8_t floor{0u}; floor < kFloors; floor++) {
    auto const z{static_cast<uint8_t>(floor * kLayersPerFloor)};
    // Cannot fail: the floors lie within the cube.
    utl::Discard(DrawBox(frame, Voxel{0u, kCabinY, z},
                         Voxel{kFloorEnd, kCabinEndY, z}, BoxStyle::kEdges));
  }
}

void DrawCabin(Frame& frame, uint8_t z, bool is_open) {
  auto const top{static_cast<uint8_t>(z + 1u)};
  // Cannot fail: the cabin and its cable lie within the cube.
  utl::Discard(DrawBox(frame, Voxel{kCabinX, kCabinY, z},
                       Voxel{kLastCoordinate, kCabinEndY, z},
                       BoxStyle::kFilled));
  utl::Discard(DrawBox(frame, Voxel{kCabinX, kCabinY, top},
                       Voxel{kLastCoordinate, kCabinEndY, top},
                       BoxStyle::kEdges));
  utl::Discard(DrawBox(frame, Voxel{kCable, kDoor, top},
                       Voxel{kCable, kDoor, kLastCoordinate},
                       BoxStyle::kFilled));
  if (is_open) {
    frame.ClearVoxel(kCabinX, kDoor, top);
    frame.ClearVoxel(kCabinX, kDoor + 1u, top);
  }
}

}  // namespace

Lift::Lift(uint16_t milliseconds_per_step)
    : milliseconds_per_step_{milliseconds_per_step} {}

void Lift::Step() { step_++; }

void Lift::Draw(Frame& frame) const {
  frame.ClearVoxels();
  DrawFloors(frame);
  auto const stop{static_cast<uint8_t>(step_ / kStepsPerStop)};
  auto const at{static_cast<uint8_t>(step_ % kStepsPerStop)};
  auto const next{static_cast<uint8_t>((stop + 1u) % kStops)};
  uint8_t const from{LayerOf(stop)};
  uint8_t const ridden{StepsInto(at, kRide)};
  auto const left{static_cast<uint8_t>(kRide.steps - ridden)};
  // Half a layer more, as the division rounds down.
  constexpr uint8_t kHalf{kRide.steps / 2u};
  auto const z{static_cast<uint8_t>(
      ((from * left) + (LayerOf(next) * ridden) + kHalf) / kRide.steps)};
  DrawCabin(frame, z, (at >= kOpened) && (at < kClosed));
  auto const head{static_cast<uint8_t>(z + 1u)};
  uint8_t const out{StepsInto(at, kOut)};
  if (out < kOut.steps) {
    // From the place in the cabin to x 0, and away.
    auto const gone{static_cast<uint8_t>((out * (kPlace + 1u)) / kOut.steps)};
    frame.SetVoxel(static_cast<uint8_t>(kPlace - gone), RowOf(next), head);
  }
  uint8_t const in{StepsInto(at, kIn)};
  frame.SetVoxel(static_cast<uint8_t>((in * kPlace) / kIn.steps), RowOf(stop),
                 head);
}

}  // namespace ledcube
