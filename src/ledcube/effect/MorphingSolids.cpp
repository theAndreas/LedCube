// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/effect/MorphingSolids.h"

#include <Utl.h>
#include <stdint.h>
#include <utl/min_max.h>
#include <utl/utility.h>

#include "ledcube/Frame.h"
#include "ledcube/effect/corner.h"
#include "ledcube/effect/progress.h"
#include "ledcube/math/square_root.h"

namespace ledcube {
namespace {

using Settings = internal::MorphingSolidsSettings;
using internal::Solid;

constexpr uint8_t kStepsPerSolid{Settings::kStaySteps + Settings::kMorphSteps};

// Distances are in eighths of half a voxel: fine enough to weigh them, and a
// squared one, at most 147 * 64, fits 16 bits.
constexpr uint8_t kParts{8u};
constexpr uint8_t kSquaredParts{kParts * kParts};

// The hulls: how far from the middle of the cube each lies, and how far from it
// a voxel may lie that is lit, which leaves no hole in one.
constexpr uint8_t kSphereRadius{54u};
constexpr uint8_t kCubeReach{5u * kParts};
constexpr uint8_t kOctahedronReach{8u * kParts};
constexpr uint8_t kRingRadius{5u * kParts};
constexpr uint8_t kRingThickness{16u};
constexpr int8_t kReachOfAHull{8};

// One over the root of 3, by which the sum of the coordinates of a voxel is its
// distance along the normal of a face of the octahedron: 4 / 7.
constexpr uint8_t kNormalParts{4u};
constexpr uint8_t kNormalWhole{7u};

// The voxels from the middle of the cube to a face.
constexpr uint8_t kHalfSide{kLedsPerSide / 2u};
constexpr uint8_t kVoxelsOfACorner{kHalfSide * kHalfSide * kHalfSide};

// The root of `squared` half voxels, squared, in the parts of a distance.
int_fast16_t RootInParts(uint_fast16_t squared) {
  return internal::SquareRoot(squared * kSquaredParts);
}

/*
 * How far a voxel lies outside the hull of `solid`, below 0 inside it. The
 * voxel by its distance from the middle of the cube along each axis, in half
 * voxels: 1, 3, 5 or 7.
 */
int_fast16_t DistanceTo(Solid solid, Voxel aside) {
  auto const across{
      static_cast<uint16_t>((aside.x * aside.x) + (aside.y * aside.y))};
  auto const up{static_cast<uint8_t>(aside.z * aside.z)};
  switch (solid) {
    case Solid::kSphere:
      return static_cast<int_fast16_t>(
          RootInParts(static_cast<uint16_t>(across + up)) - kSphereRadius);
    case Solid::kCube: {
      uint8_t const farthest{utl::Max(utl::Max(aside.x, aside.y), aside.z)};
      return static_cast<int_fast16_t>((farthest * kParts) - kCubeReach);
    }
    case Solid::kOctahedron: {
      auto const sum{(aside.x + aside.y + aside.z) * kParts};
      return static_cast<int_fast16_t>(
          ((sum - kOctahedronReach) * kNormalParts) / kNormalWhole);
    }
    case Solid::kRing: {
      auto const from_the_ring{RootInParts(across) - kRingRadius};
      auto const above{aside.z * kParts};
      auto const squared{static_cast<uint16_t>((from_the_ring * from_the_ring) +
                                               (above * above))};
      return static_cast<int_fast16_t>(internal::SquareRoot(squared) -
                                       kRingThickness);
    }
  }
  // No solid: a voxel is far from it.
  return kSphereRadius;
}

// The solid that follows `solid`, the first one after the last.
Solid After(Solid solid) {
  return static_cast<Solid>((utl::to_underlying(solid) + 1u) %
                            internal::kSolids);
}

// The coordinate `voxels` from the middle of the cube, toward 0 where `side` is
// 0, else toward 7.
uint8_t FromTheMiddle(uint8_t voxels, uint8_t side) {
  constexpr uint8_t kBelowTheMiddle{kHalfSide - 1u};
  return static_cast<uint8_t>((side == 0u) ? (kBelowTheMiddle - voxels)
                                           : (kHalfSide + voxels));
}

// Lights the voxel `voxels` from the middle of the cube in each of its eight
// corners, as every solid is the same in all of them.
void LightInEachCorner(Frame& frame, Voxel voxels) {
  for (uint_fast8_t i{0u}; i < internal::kCorners; i++) {
    Voxel const corner{internal::CornerVoxel(static_cast<uint8_t>(i))};
    frame.SetVoxel(FromTheMiddle(voxels.x, corner.x),
                   FromTheMiddle(voxels.y, corner.y),
                   FromTheMiddle(voxels.z, corner.z));
  }
}

constexpr uint8_t ToHalfVoxels(uint8_t voxels) {
  return static_cast<uint8_t>((2u * voxels) + 1u);
}

// Whether the voxel `voxels` from the middle lies at the hull `morphed` steps
// on the way from `solid` to the next one.
bool IsAtTheHull(Voxel voxels, Solid solid, uint8_t morphed) {
  Voxel const aside{ToHalfVoxels(voxels.x), ToHalfVoxels(voxels.y),
                    ToHalfVoxels(voxels.z)};
  auto const left{Settings::kMorphSteps - morphed};
  // Each distance is at most 64 parts, so that the sum stays within 16 bits.
  auto const weighted{(DistanceTo(solid, aside) * left) +
                      (DistanceTo(After(solid), aside) * morphed)};
  auto const distance{weighted / Settings::kMorphSteps};
  return (distance >= -kReachOfAHull) && (distance <= kReachOfAHull);
}

}  // namespace

namespace internal {

void DrawMorphed(Frame& frame, Solid solid, uint8_t morphed) {
  frame.ClearVoxels();
  // An eighth of the cube alone, as the roots for all of it would take the AVR
  // eight times as long.
  for (uint_fast8_t i{0u}; i < kVoxelsOfACorner; i++) {
    Voxel const voxels{static_cast<uint8_t>(i % kHalfSide),
                       static_cast<uint8_t>((i / kHalfSide) % kHalfSide),
                       static_cast<uint8_t>(i / (kHalfSide * kHalfSide))};
    if (IsAtTheHull(voxels, solid, morphed)) {
      LightInEachCorner(frame, voxels);
    }
  }
}

}  // namespace internal

MorphingSolids::MorphingSolids(uint16_t milliseconds_per_step)
    : milliseconds_per_step_{milliseconds_per_step} {}

void MorphingSolids::Step() {
  step_++;
  if (step_ == kStepsPerSolid) {
    step_ = 0u;
    solid_ = After(solid_);
  }
}

void MorphingSolids::Draw(Frame& frame) const {
  uint8_t const morphed{internal::StepsInto(
      step_, internal::Movement{Settings::kStaySteps, Settings::kMorphSteps})};
  internal::DrawMorphed(frame, solid_, morphed);
}

}  // namespace ledcube
