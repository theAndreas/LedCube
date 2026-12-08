// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/effect/Rain.h"

#include <Utl.h>
#include <stdint.h>
#include <utl/bit.h>

#include "ledcube/Frame.h"
#include "ledcube/effect/random.h"

namespace ledcube {
namespace {

using Bits = utl::Bit<uint8_t>;

constexpr uint8_t kColumns{kLedsPerSide * kLedsPerSide};
// The heights above the cube a drop waits at, 8 to 15.
constexpr uint8_t kAbove{kLedsPerSide};
// x in the lowest 3 bits of a column, y above them.
constexpr uint8_t kXBits{0x7u};
constexpr uint8_t kBitsOfX{3u};

}  // namespace

void Rain::Step() {
  if (!started_) {
    for (Drop& drop : drops_) {
      drop = Anew();
    }
    started_ = true;
  }
  for (Drop& drop : drops_) {
    if (drop.height == 0u) {
      drop = Anew();
    } else {
      drop.height = static_cast<uint8_t>(drop.height - 1u);
    }
  }
}

void Rain::Draw(Frame& frame) const {
  frame.ClearVoxels();
  if (!started_) {
    return;
  }
  for (Drop const& drop : drops_) {
    if (drop.height < kAbove) {
      frame.SetVoxelFast(Bits::ReadBitGroup(drop.column, kXBits),
                         Bits::ShiftDown(drop.column, kBitsOfX), drop.height);
    }
  }
}

// A drop over a column of chance, waiting 1 to 8 steps above the cube.
Rain::Drop Rain::Anew() {
  auto const column{
      static_cast<uint8_t>(internal::EffectRandom().Below(kColumns))};
  auto const wait{static_cast<uint8_t>(internal::EffectRandom().Below(kAbove))};
  return Drop{column, static_cast<uint8_t>(kAbove + wait)};
}

}  // namespace ledcube
