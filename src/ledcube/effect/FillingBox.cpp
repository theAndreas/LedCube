// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/effect/FillingBox.h"

#include <Utl.h>
#include <stdint.h>
#include <utl/bit.h>
#include <utl/utility.h>

#include "ledcube/Frame.h"
#include "ledcube/effect/corner.h"
#include "ledcube/effect/random.h"
#include "ledcube/graphics/draw.h"

namespace ledcube {
namespace {

// Every set of the axes but all three.
constexpr uint32_t kSetsOfAxes{7u};

uint8_t AxesOfChance() {
  return static_cast<uint8_t>(internal::EffectRandom().Below(kSetsOfAxes));
}

// Draws the box at `place`, `size` voxels thick.
void DrawBoxAt(Frame& frame, internal::BoxPlace place, uint8_t size) {
  auto const reach{[place, size](Axis axis) {
    bool const whole{
        utl::Bit<uint8_t>::ReadBit(place.whole, utl::to_underlying(axis))};
    return whole ? kLastCoordinate : static_cast<uint8_t>(size - 1u);
  }};
  Voxel const corner{internal::CornerVoxel(place.corner)};
  Voxel const inward{reach(Axis::kX), reach(Axis::kY), reach(Axis::kZ)};
  Voxel const opposite{internal::Opposite(corner, inward)};
  // Cannot fail: both corners lie within the cube, and the style is named.
  DrawBox(frame, corner, opposite, BoxStyle::kFilled);
}

}  // namespace

FillingBox::FillingBox(uint16_t milliseconds_per_step)
    : milliseconds_per_step_{milliseconds_per_step} {}

void FillingBox::Step() {
  // At the first step, not in the constructor, so that a Playlist that holds
  // it is made when compiling (M-5).
  if (step_ == 0u) {
    auto const corner{static_cast<uint8_t>(
        internal::EffectRandom().Below(internal::kCorners))};
    from_ = internal::BoxPlace{corner, AxesOfChance()};
    // The corner opposite, so that it never shrinks where it grew: of two
    // corners along an axis that is whole, the box is the same.
    auto const opposite{
        static_cast<uint8_t>((internal::kCorners - 1u) - corner)};
    into_ = internal::BoxPlace{opposite, AxesOfChance()};
  }
  if (!IsDone()) {
    step_++;
  }
}

void FillingBox::Draw(Frame& frame) const {
  frame.ClearVoxels();
  if (step_ == 0u) {
    return;  // Dark until the first step draws its places
  }
  if (step_ <= kLedsPerSide) {
    DrawBoxAt(frame, from_, step_);
  } else {
    DrawBoxAt(frame, into_, static_cast<uint8_t>((2u * kLedsPerSide) - step_));
  }
}

}  // namespace ledcube
