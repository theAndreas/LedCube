// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/effect/Seasons.h"

#include <Utl.h>
#include <stdint.h>
#include <utl/attributes.h>
#include <utl/bit.h>

#include "ledcube/Frame.h"
#include "ledcube/effect/random.h"
#include "ledcube/graphics/VoxelOrder.h"
#include "ledcube/graphics/draw.h"
#include "ledcube/math/distance.h"

namespace ledcube {
namespace {

using Settings = internal::SeasonsSettings;

// Every voxel is asked once a season whether it is a leaf's place.
constexpr uint8_t kVoxelsPerStep{8u};
constexpr uint8_t kSeasonSteps{internal::kVoxelsInOrder / kVoxelsPerStep};
constexpr uint8_t kAutumn{Settings::kAutumnStart};
static_assert(kAutumn >= kSeasonSteps, "leaves that are out before they fall");
static_assert(Settings::kStepsPerYear >=
                  (kAutumn + kSeasonSteps + kLedsPerSide),
              "a year in which every leaf reaches the ground");

constexpr Voxel kFootOfTheTrunk{3u, 3u, 0u};
constexpr Voxel kTopOfTheTrunk{4u, 4u, 3u};
// The layer the four branches end in, and how far from the faces.
constexpr uint8_t kEndOfTheBranches{6u};
constexpr uint8_t kLowBranch{2u};
constexpr uint8_t kHighBranch{kLastCoordinate - kLowBranch};

// The crown, a ball about the axis: the layer of its middle, its lowest layer,
// and its squared radius in half voxels.
constexpr uint8_t kMiddleOfTheCrown{5u};
constexpr uint8_t kLowestOfTheCrown{3u};
constexpr uint8_t kCrown{34u};

// Whether a leaf has its place at `voxel`.
bool IsInTheCrown(Voxel voxel) {
  auto const above{
      static_cast<int8_t>((2 * voxel.z) - (2 * kMiddleOfTheCrown))};
  uint8_t const aside_x{internal::SquaredHalfVoxelsFromCenter(voxel.x)};
  uint8_t const aside_y{internal::SquaredHalfVoxelsFromCenter(voxel.y)};
  // At most 49 + 49 + 100.
  auto const distance{
      static_cast<uint8_t>(aside_x + aside_y + internal::Squared(above))};
  return (voxel.z >= kLowestOfTheCrown) && (distance <= kCrown);
}

// Lets what falls in `fallen` fall by a layer; what lies on the ground stays.
void LetFall(Frame& fallen) {
  for (uint8_t y{0u}; y < kLedsPerSide; y++) {
    uint8_t const landing{fallen.GetVoxelsX(y, 1u)};
    uint8_t const lying{fallen.GetVoxelsX(y, 0u)};
    fallen.SetVoxelsX(y, 0u, utl::Bit<uint8_t>::Combine(landing, lying));
    for (uint8_t z{1u}; z < kLastCoordinate; z++) {
      auto const above{static_cast<uint8_t>(z + 1u)};
      fallen.SetVoxelsX(y, z, fallen.GetVoxelsX(y, above));
    }
    fallen.SetVoxelsX(y, kLastCoordinate, 0u);
  }
}

void DrawTheTree(Frame& frame) {
  // None of them can fail: they lie within the cube.
  utl::Discard(
      DrawBox(frame, kFootOfTheTrunk, kTopOfTheTrunk, BoxStyle::kFilled));
  constexpr uint8_t kLow{kFootOfTheTrunk.x};
  constexpr uint8_t kHigh{kTopOfTheTrunk.x};
  constexpr uint8_t kStart{kTopOfTheTrunk.z};
  constexpr uint8_t kEnd{kEndOfTheBranches};
  utl::Discard(DrawLine(frame, Voxel{kLow, kLow, kStart},
                        Voxel{kLowBranch, kLowBranch, kEnd}));
  utl::Discard(DrawLine(frame, Voxel{kLow, kHigh, kStart},
                        Voxel{kLowBranch, kHighBranch, kEnd}));
  utl::Discard(DrawLine(frame, Voxel{kHigh, kLow, kStart},
                        Voxel{kHighBranch, kLowBranch, kEnd}));
  utl::Discard(DrawLine(frame, Voxel{kHigh, kHigh, kStart},
                        Voxel{kHighBranch, kHighBranch, kEnd}));
}

}  // namespace

Seasons::Seasons(uint16_t milliseconds_per_step)
    : milliseconds_per_step_{milliseconds_per_step} {}

void Seasons::Step() {
  LetFall(fallen_);
  bool const is_autumn{step_ >= kAutumn};
  auto const of_the_season{
      static_cast<uint8_t>(is_autumn ? (step_ - kAutumn) : step_)};
  if (of_the_season == 0u) {
    order_ = internal::OrderOfChance();
  }
  if (of_the_season < kSeasonSteps) {
    for (uint8_t count{0u}; count < kVoxelsPerStep; count++) {
      Voxel const voxel{order_.Next()};
      if (is_autumn) {
        Drop(voxel);
      } else {
        ComeOut(voxel);
      }
    }
  }
  step_++;
  if (step_ == Settings::kStepsPerYear) {
    step_ = 0u;
  }
}

void Seasons::Draw(Frame& frame) const {
  for (uint8_t z{0u}; z < kLedsPerSide; z++) {
    for (uint8_t y{0u}; y < kLedsPerSide; y++) {
      uint8_t const on_the_tree{leaves_.GetVoxelsX(y, z)};
      uint8_t const off_the_tree{fallen_.GetVoxelsX(y, z)};
      frame.SetVoxelsX(y, z,
                       utl::Bit<uint8_t>::Combine(on_the_tree, off_the_tree));
    }
  }
  DrawTheTree(frame);
}

// A leaf comes out at `voxel`, if it is the place of one, and what lies on the
// ground below it is gone.
void Seasons::ComeOut(Voxel voxel) {
  fallen_.ClearVoxel(voxel.x, voxel.y, 0u);
  if (IsInTheCrown(voxel)) {
    leaves_.SetVoxel(voxel.x, voxel.y, voxel.z);
  }
}

// The leaf at `voxel`, if there is one, leaves the tree.
void Seasons::Drop(Voxel voxel) {
  if (leaves_.GetVoxel(voxel.x, voxel.y, voxel.z) != 0u) {
    leaves_.ClearVoxel(voxel.x, voxel.y, voxel.z);
    fallen_.SetVoxel(voxel.x, voxel.y, voxel.z);
  }
}

}  // namespace ledcube
