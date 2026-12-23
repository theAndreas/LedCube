// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/effect/GrowingBox.h"

#include <Utl.h>
#include <stdint.h>
#include <utl/bit.h>

#include "ledcube/Frame.h"
#include "ledcube/effect/random.h"
#include "ledcube/graphics/draw.h"

namespace ledcube {
namespace {

constexpr uint8_t kCorners{8u};
// The bits of a corner's number, each set where the corner lies at 7 along
// its axis.
constexpr uint8_t kXBit{0u};
constexpr uint8_t kYBit{1u};
constexpr uint8_t kZBit{2u};

// The voxel of the corner of number `corner`, 0 to 7.
Voxel CornerVoxel(uint8_t corner) {
  auto const along{[corner](uint8_t bit) {
    return utl::Bit<uint8_t>::ReadBit(corner, bit) ? kLastCoordinate
                                                   : uint8_t{0u};
  }};
  return Voxel{along(kXBit), along(kYBit), along(kZBit)};
}

// The corner opposite `corner` of the box of `size` voxels a side in it.
Voxel Opposite(Voxel corner, uint8_t size) {
  auto const reach{static_cast<uint_fast8_t>(size - 1u)};
  auto const inward{[reach](uint8_t coordinate) {
    return static_cast<uint8_t>((coordinate == 0u) ? reach
                                                   : (kLastCoordinate - reach));
  }};
  return Voxel{inward(corner.x), inward(corner.y), inward(corner.z)};
}

// Draws the edges of the box of `size` voxels a side in `corner`.
void DrawBoxInCorner(Frame& frame, Voxel corner, uint8_t size) {
  // Cannot fail: both corners lie within the cube, and the style is named.
  DrawBox(frame, corner, Opposite(corner, size), BoxStyle::kEdges);
}

}  // namespace

GrowingBox::GrowingBox(uint16_t milliseconds_per_step)
    : milliseconds_per_step_{milliseconds_per_step} {}

void GrowingBox::Step() {
  // At the first step, not in the constructor, so that a Playlist that holds
  // it is made when compiling (M-5).
  if (step_ == 0u) {
    from_ = static_cast<uint8_t>(internal::EffectRandom().Below(kCorners));
    // One of the seven others, so that it does not shrink where it grew.
    auto const onward{static_cast<uint_fast8_t>(
        1u + internal::EffectRandom().Below(kCorners - 1u))};
    into_ = static_cast<uint8_t>((from_ + onward) % kCorners);
  }
  if (!IsDone()) {
    step_++;
  }
}

void GrowingBox::Draw(Frame& frame) const {
  frame.ClearVoxels();
  if (step_ == 0u) {
    return;  // Dark until the first step draws its corners
  }
  if (step_ <= kLedsPerSide) {
    DrawBoxInCorner(frame, CornerVoxel(from_), step_);
  } else {
    auto const size{static_cast<uint8_t>((2u * kLedsPerSide) - step_)};
    DrawBoxInCorner(frame, CornerVoxel(into_), size);
  }
}

}  // namespace ledcube
