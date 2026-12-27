// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/effect/SortedColumns.h"

#include <stdint.h>

#include "ledcube/Frame.h"
#include "ledcube/effect/columns.h"
#include "ledcube/effect/random.h"
#include "ledcube/graphics/ColumnOrder.h"

namespace ledcube {
namespace {

using Settings = internal::SortedColumnsSettings;

// The keys of a ColumnOrder, of 12 bits.
constexpr uint32_t kKeys{4096u};

// The column at `place` of the line, given by its voxel of the bottom layer:
// row by row, every other row backward, so that neighbors touch.
Voxel ColumnAt(uint_fast8_t place) {
  auto const y{static_cast<uint8_t>(place / kLedsPerSide)};
  auto const along{static_cast<uint8_t>(place % kLedsPerSide)};
  bool const backward{(y % 2u) != 0u};
  auto const x{backward ? static_cast<uint8_t>(kLastCoordinate - along)
                        : along};
  return Voxel{x, y, 0u};
}

}  // namespace

SortedColumns::SortedColumns(uint16_t milliseconds_per_step)
    : milliseconds_per_step_{milliseconds_per_step} {}

void SortedColumns::Step() {
  if (IsDone()) {
    return;
  }
  // At the first step, not in the constructor, so that a Playlist that holds
  // it is made when compiling (M-5).
  if (steps_ == 0u) {
    Shuffle();
  } else if (steps_ >= Settings::kHold) {
    // Once sorted, a pass changes nothing: they stand still.
    SortFrom(static_cast<uint8_t>(steps_ % 2u));
  } else {
    // They stand still, to be seen unsorted.
  }
  steps_ = static_cast<uint8_t>(steps_ + 1u);
}

void SortedColumns::Draw(Frame& frame) const {
  for (uint_fast8_t place{0u}; place < internal::kColumns; place++) {
    Voxel const column{ColumnAt(place)};
    frame.SetVoxelsZ(column.x, column.y,
                     internal::LowestLayers(heights_[place]));
  }
}

void SortedColumns::Shuffle() {
  internal::ColumnOrder const order{
      static_cast<uint16_t>(internal::EffectRandom().Below(kKeys))};
  for (uint_fast8_t place{0u}; place < internal::kColumns; place++) {
    // Eight columns at each height, as each has a place of its own.
    auto const drawn{order.PlaceOf(ColumnAt(place))};
    heights_[place] = static_cast<uint8_t>((drawn % kLedsPerSide) + 1u);
  }
}

// A pass of an odd-even transposition sort, over the pairs from `first` on, 0
// or 1.
void SortedColumns::SortFrom(uint8_t first) {
  auto const pairs{static_cast<uint8_t>((internal::kColumns - first) / 2)};
  for (uint_fast8_t i{0u}; i < pairs; i++) {
    auto const place{static_cast<uint8_t>(first + (i * 2u))};
    uint8_t const height{heights_[place]};
    uint8_t const next{heights_[place + 1u]};
    if (height > next) {
      heights_[place] = next;
      heights_[place + 1u] = height;
    }
  }
}

}  // namespace ledcube
