// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/effect/Inchworm.h"

#include <stdint.h>
#include <utl/limits.h>

#include "ledcube/Frame.h"
#include "ledcube/effect/progress.h"
#include "ledcube/effect/small_cube.h"
#include "ledcube/math/sine.h"

namespace ledcube {
namespace {

using Settings = internal::InchwormSettings;

// Places are in eighths of a voxel. The corner of its body runs along a square,
// as the body is 2 voxels wide.
constexpr uint8_t kParts{8u};
constexpr uint8_t kSide{internal::kLastSmallCube * kParts};
constexpr uint8_t kSidesOfTheFloor{4u};
constexpr uint8_t kRound{kSide * kSidesOfTheFloor};

// From its tail to its head where it lies flat, and by how much that shortens
// as it arches.
constexpr uint8_t kLength{7u * kParts};
constexpr uint8_t kStride{4u * kParts};
static_assert((kRound % kStride) == 0u,
              "a tail that ends a round at its start");
static_assert(kStride < kLength, "a tail that stays behind the head");

constexpr uint8_t kPull{Settings::kStepsPerPull};
static_assert(kPull <= (utl::numeric_limits<uint8_t>::Max() / 2u),
              "a loop whose steps fit their counter");
constexpr uint8_t kStepsPerLoop{2u * kPull};

// The body is drawn as small cubes, near enough to leave no gap in the arch.
constexpr uint8_t kPieces{16u};
constexpr uint8_t kAnglePerPiece{kHalfTurn / kPieces};

constexpr uint8_t ToVoxel(uint8_t parts) {
  return static_cast<uint8_t>((parts + (kParts / 2u)) / kParts);
}

// The way made in the steps of `movement` until `step`, of a whole stride.
uint8_t WayAt(uint8_t step, internal::Movement movement) {
  return static_cast<uint8_t>((internal::StepsInto(step, movement) * kStride) /
                              kPull);
}

// The place on the floor `along` the square, from its corner at 0, 0 on.
Voxel OnTheFloor(uint16_t along) {
  auto const side{static_cast<uint8_t>((along / kSide) % kSidesOfTheFloor)};
  uint8_t const gone{ToVoxel(static_cast<uint8_t>(along % kSide))};
  constexpr uint8_t kFar{internal::kLastSmallCube};
  auto const left{static_cast<uint8_t>(kFar - gone)};
  switch (side) {
    case 0u:
      return Voxel{gone, 0u, 0u};
    case 1u:
      return Voxel{kFar, gone, 0u};
    case 2u:
      return Voxel{left, kFar, 0u};
    default:
      return Voxel{0u, left, 0u};
  }
}

// The height of the back at `wave` of its arch, whose middle is at `height`.
uint8_t HeightAt(int8_t wave, uint8_t height) {
  return ToVoxel(static_cast<uint8_t>((height * wave) / internal::kWavePeak));
}

}  // namespace

Inchworm::Inchworm(uint16_t milliseconds_per_step)
    : milliseconds_per_step_{milliseconds_per_step} {}

void Inchworm::Step() {
  step_++;
  if (step_ == kStepsPerLoop) {
    tail_ = static_cast<uint8_t>((tail_ + kStride) % kRound);
    step_ = 0u;
  }
}

void Inchworm::Draw(Frame& frame) const {
  frame.ClearVoxels();
  uint8_t const pulled{WayAt(step_, internal::Movement{0u, kPull})};
  uint8_t const reached{WayAt(step_, internal::Movement{kPull, kPull})};
  // It arches as much as it is shorter than it lies flat.
  auto const height{static_cast<uint8_t>(pulled - reached)};
  auto const length{static_cast<uint8_t>(kLength - height)};
  for (uint_fast8_t i{0u}; i <= kPieces; i++) {
    auto const piece{static_cast<uint8_t>(i)};
    auto const from_the_tail{static_cast<uint8_t>((piece * length) / kPieces)};
    Voxel corner{
        OnTheFloor(static_cast<uint16_t>(tail_ + pulled + from_the_tail))};
    int8_t const wave{Sine(static_cast<uint8_t>(piece * kAnglePerPiece))};
    corner.z = HeightAt(wave, height);
    internal::DrawSmallCube(frame, corner);
  }
}

}  // namespace ledcube
