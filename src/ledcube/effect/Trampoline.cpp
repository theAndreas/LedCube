// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/effect/Trampoline.h"

#include <Utl.h>
#include <stdint.h>
#include <utl/limits.h>

#include "ledcube/Frame.h"
#include "ledcube/effect/small_cube.h"

namespace ledcube {
namespace {

using Settings = internal::TrampolineSettings;

constexpr uint8_t kAir{Settings::kAirSteps};
constexpr uint8_t kOnTheSheet{Settings::kSheetSteps};
constexpr uint16_t kStepsPerJump{kAir + kOnTheSheet};
static_assert(kStepsPerJump <= utl::numeric_limits<uint8_t>::Max(),
              "a jump whose steps fit their counter");

// The layer of the sheet at rest, how far its middle gives way, and how high
// the ball, 2 x 2 x 2 voxels, flies above it.
constexpr uint8_t kSheet{2u};
constexpr uint8_t kDepth{2u};
constexpr uint8_t kPeak{3u};
static_assert((kSheet + kPeak + 1u) <= internal::kLastSmallCube,
              "a ball that stays within the cube");
constexpr uint8_t kBall{3u};
// The layer the ball lies in on the sheet at rest.
constexpr uint8_t kOnTop{kSheet + 1u};

// How far the middle is from the edge of the cube.
constexpr uint8_t kMiddle{3u};
// Rounds a part of that way to the nearest voxel.
constexpr uint8_t kRounding{kMiddle / 2u};

// The height at `step` of a throw of `steps` that rises to `peak`, rounded: a
// parabola, 0 at its start and its end.
struct Throw {
  uint8_t steps;
  uint8_t peak;
};
uint8_t HeightAt(uint8_t step, Throw thrown) {
  // At most a quarter of 255 * 255 times 4 times the peak: within 32 bits.
  uint32_t const left{static_cast<uint32_t>(thrown.steps) - step};
  uint32_t const whole{static_cast<uint32_t>(thrown.steps) * thrown.steps};
  uint32_t const height{step * left * 4u * thrown.peak};
  return static_cast<uint8_t>((height + (whole / 2u)) / whole);
}

constexpr uint8_t FromTheEdge(uint8_t coordinate) {
  return (coordinate <= kMiddle)
             ? coordinate
             : static_cast<uint8_t>(kLastCoordinate - coordinate);
}

// Lights the sheet, its middle `depth` layers down and its edge at rest.
void DrawTheSheet(Frame& frame, uint8_t depth) {
  for (uint8_t y{0u}; y < kLedsPerSide; y++) {
    for (uint8_t x{0u}; x < kLedsPerSide; x++) {
      uint8_t const along_x{FromTheEdge(x)};
      uint8_t const along_y{FromTheEdge(y)};
      uint8_t const inward{(along_x < along_y) ? along_x : along_y};
      auto const down{
          static_cast<uint8_t>(((depth * inward) + kRounding) / kMiddle)};
      frame.SetVoxel(x, y, static_cast<uint8_t>(kSheet - down));
    }
  }
}

// Lights the four legs at the corners, below the sheet.
void DrawTheLegs(Frame& frame) {
  for (uint8_t z{0u}; z < kSheet; z++) {
    frame.SetVoxel(0u, 0u, z);
    frame.SetVoxel(kLastCoordinate, 0u, z);
    frame.SetVoxel(0u, kLastCoordinate, z);
    frame.SetVoxel(kLastCoordinate, kLastCoordinate, z);
  }
}

}  // namespace

Trampoline::Trampoline(uint16_t milliseconds_per_step)
    : milliseconds_per_step_{milliseconds_per_step} {}

void Trampoline::Step() {
  step_++;
  if (step_ == kStepsPerJump) {
    step_ = 0u;
  }
}

void Trampoline::Draw(Frame& frame) const {
  frame.ClearVoxels();
  bool const is_flying{step_ < kAir};
  uint8_t const height{is_flying ? HeightAt(step_, Throw{kAir, kPeak})
                                 : uint8_t{0u}};
  auto const pressed{static_cast<uint8_t>(is_flying ? 0 : (step_ - kAir))};
  uint8_t const depth{HeightAt(pressed, Throw{kOnTheSheet, kDepth})};
  DrawTheLegs(frame);
  DrawTheSheet(frame, depth);
  auto const ball{static_cast<uint8_t>(kOnTop + height - depth)};
  internal::DrawSmallCube(frame, Voxel{kBall, kBall, ball});
}

}  // namespace ledcube
