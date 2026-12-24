// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/effect/CirclingArrow.h"

#include <Utl.h>
#include <avr/pgmspace.h>
#include <stdint.h>
#include <utl/array.h>
#include <utl/flash_span.h>

#include "ledcube/Frame.h"
#include "ledcube/text/glyph.h"
#include "ledcube/text/ring.h"

namespace ledcube {
namespace {

// The columns of the arrow from its tail to its point, bit z for the voxel in
// layer z: a shaft of 2 voxels and a head of 8.
constexpr utl::array<uint8_t, kLedsPerSide> kArrow PROGMEM{
    {0x18u, 0x18u, 0x18u, 0x18u, 0xFFu, 0x7Eu, 0x3Cu, 0x18u}};

}  // namespace

CirclingArrow::CirclingArrow(uint16_t milliseconds_per_step)
    : milliseconds_per_step_{milliseconds_per_step} {}

void CirclingArrow::Step() {
  tail_ = static_cast<uint8_t>((tail_ + 1u) % internal::kRingLength);
}

void CirclingArrow::Draw(Frame& frame) const {
  frame.ClearVoxels();
  for (uint_fast8_t column{0u}; column < kLedsPerSide; column++) {
    auto const index{
        static_cast<uint8_t>((tail_ + column) % internal::kRingLength)};
    internal::ColumnAt const at{internal::ColumnOnRing(index)};
    frame.SetVoxelsZ(at.x, at.y, utl::flash_span<uint8_t>{kArrow}[column]);
  }
}

}  // namespace ledcube
