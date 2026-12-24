// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/effect/GrowingBox.h"

#include <stdint.h>

#include "ledcube/Frame.h"
#include "ledcube/effect/corner.h"
#include "ledcube/effect/random.h"
#include "ledcube/graphics/draw.h"

namespace ledcube {
namespace {

// Draws the edges of the box of `size` voxels a side in `corner`.
void DrawBoxInCorner(Frame& frame, Voxel corner, uint8_t size) {
  auto const reach{static_cast<uint8_t>(size - 1u)};
  Voxel const opposite{internal::Opposite(corner, Voxel{reach, reach, reach})};
  // Cannot fail: both corners lie within the cube, and the style is named.
  DrawBox(frame, corner, opposite, BoxStyle::kEdges);
}

}  // namespace

GrowingBox::GrowingBox(uint16_t milliseconds_per_step)
    : milliseconds_per_step_{milliseconds_per_step} {}

void GrowingBox::Step() {
  // At the first step, not in the constructor, so that a Playlist that holds
  // it is made when compiling (M-5).
  if (step_ == 0u) {
    from_ = static_cast<uint8_t>(
        internal::EffectRandom().Below(internal::kCorners));
    // One of the seven others, so that it does not shrink where it grew.
    auto const onward{static_cast<uint_fast8_t>(
        1u + internal::EffectRandom().Below(internal::kCorners - 1u))};
    into_ = static_cast<uint8_t>((from_ + onward) % internal::kCorners);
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
    DrawBoxInCorner(frame, internal::CornerVoxel(from_), step_);
  } else {
    auto const size{static_cast<uint8_t>((2u * kLedsPerSide) - step_)};
    DrawBoxInCorner(frame, internal::CornerVoxel(into_), size);
  }
}

}  // namespace ledcube
