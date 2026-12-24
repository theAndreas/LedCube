// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/effect/RisingPyramid.h"

#include <Utl.h>
#include <stdint.h>
#include <utl/bit.h>
#include <utl/min_max.h>

#include "ledcube/Frame.h"
#include "ledcube/effect/edge.h"

namespace ledcube {
namespace {

// The voxels of a column at the x and y of `column` at the full height.
uint8_t FullHeight(Voxel column) {
  return static_cast<uint8_t>((2u * internal::VoxelsToTheEdge(column)) + 1u);
}

}  // namespace

RisingPyramid::RisingPyramid(uint16_t milliseconds_per_step)
    : milliseconds_per_step_{milliseconds_per_step} {}

void RisingPyramid::Step() {
  if (!done_) {
    done_ = position_.Step();
  }
}

void RisingPyramid::Draw(Frame& frame) const {
  // Each column is written, which darkens what the frame held before.
  auto const risen{static_cast<uint8_t>(position_.position() + 1u)};
  for (uint_fast8_t y{0u}; y < kLedsPerSide; y++) {
    for (uint_fast8_t x{0u}; x < kLedsPerSide; x++) {
      Voxel const column{static_cast<uint8_t>(x), static_cast<uint8_t>(y), 0u};
      uint8_t const height{utl::Min(FullHeight(column), risen)};
      auto const dark{static_cast<uint8_t>(kLedsPerSide - height)};
      frame.SetVoxelsZ(column.x, column.y,
                       utl::Bit<uint8_t>::ShiftDown(internal::kRowLit, dark));
    }
  }
}

}  // namespace ledcube
