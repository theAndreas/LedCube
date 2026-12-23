// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/effect/UpAndDown.h"

#include <Utl.h>
#include <stdint.h>
#include <utl/bit.h>

#include "ledcube/Frame.h"
#include "ledcube/effect/random.h"
#include "ledcube/graphics/ColumnOrder.h"
#include "ledcube/math/Xorshift32.h"

namespace ledcube {
namespace {

using Settings = internal::UpAndDownSettings;

// The steps from the first column's start to the last one's arrival: it
// starts 63 steps after the first and then moves 7 layers.
constexpr uint8_t kMoving{(kLedsPerSide * kLedsPerSide) - 1u + kLastCoordinate};
// The steps after which the drop starts, the rise starts and it is done.
constexpr uint8_t kDropFrom{Settings::kHold};
constexpr uint8_t kRiseFrom{kDropFrom + kMoving + Settings::kHold};
constexpr uint8_t kDone{kRiseFrom + kMoving + Settings::kHold};
// The orders of the drop and of the rise, 16 bits each.
constexpr uint8_t kBitsOfOrder{16u};

// The layers moved by a voxel whose move began `since` steps ago, 0 to 7;
// none where it is to begin.
uint8_t LayersMoved(int_fast16_t since) {
  if (since <= 0) {
    return 0u;
  }
  return (since < kLastCoordinate) ? static_cast<uint8_t>(since)
                                   : kLastCoordinate;
}

}  // namespace

UpAndDown::UpAndDown(uint16_t milliseconds_per_step)
    : milliseconds_per_step_{milliseconds_per_step} {}

void UpAndDown::Step() {
  if (IsDone()) {
    return;
  }
  // At the first step, not in the constructor, so that a Playlist that holds
  // it is made when compiling (M-5).
  if (steps_ == 0u) {
    orders_ = internal::EffectRandom()();
  }
  steps_ = static_cast<uint8_t>(steps_ + 1u);
}

void UpAndDown::Draw(Frame& frame) const {
  frame.ClearVoxels();
  for (uint_fast8_t y{0u}; y < kLedsPerSide; y++) {
    for (uint_fast8_t x{0u}; x < kLedsPerSide; x++) {
      Voxel const column{static_cast<uint8_t>(x), static_cast<uint8_t>(y), 0u};
      frame.SetVoxel(column.x, column.y, LayerOf(column));
    }
  }
}

bool UpAndDown::IsDone() const { return steps_ == kDone; }

uint8_t UpAndDown::LayerOf(Voxel column) const {
  if (steps_ < kRiseFrom) {
    internal::ColumnOrder const order{static_cast<uint16_t>(orders_)};
    auto const since{
        static_cast<int_fast16_t>(steps_ - kDropFrom - order.PlaceOf(column))};
    return static_cast<uint8_t>(kLastCoordinate - LayersMoved(since));
  }
  internal::ColumnOrder const order{static_cast<uint16_t>(
      utl::Bit<uint32_t>::ShiftDown(orders_, kBitsOfOrder))};
  auto const since{
      static_cast<int_fast16_t>(steps_ - kRiseFrom - order.PlaceOf(column))};
  return LayersMoved(since);
}

}  // namespace ledcube
