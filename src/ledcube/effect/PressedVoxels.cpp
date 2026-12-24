// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/effect/PressedVoxels.h"

#include <Utl.h>
#include <stdint.h>
#include <utl/min_max.h>

#include "ledcube/Frame.h"
#include "ledcube/effect/random.h"
#include "ledcube/graphics/ColumnOrder.h"

namespace ledcube {
namespace {

// The keys of a ColumnOrder, of 12 bits.
constexpr uint32_t kKeys{4096u};

}  // namespace

PressedVoxels::PressedVoxels(uint16_t milliseconds_per_step)
    : milliseconds_per_step_{milliseconds_per_step} {}

void PressedVoxels::Step() {
  if (!done_) {
    // At the first step, not in the constructor, so that a Playlist that holds
    // it is made when compiling (M-5); the bottom layer looks alike with any.
    if (bound_.position() == 0u) {
      key_ = static_cast<uint16_t>(internal::EffectRandom().Below(kKeys));
    }
    done_ = bound_.Step();
  }
}

void PressedVoxels::Draw(Frame& frame) const {
  frame.ClearVoxels();
  internal::ColumnOrder const order{key_};
  uint8_t const bound{bound_.position()};
  for (uint_fast8_t y{0u}; y < kLedsPerSide; y++) {
    for (uint_fast8_t x{0u}; x < kLedsPerSide; x++) {
      Voxel const column{static_cast<uint8_t>(x), static_cast<uint8_t>(y), 0u};
      // Eight columns at each height, as each has a place of its own.
      auto const height{
          static_cast<uint8_t>(order.PlaceOf(column) % kLedsPerSide)};
      frame.SetVoxel(column.x, column.y, utl::Min(height, bound));
    }
  }
}

}  // namespace ledcube
