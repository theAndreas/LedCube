// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/effect/Drops.h"

#include <Utl.h>
#include <stdint.h>
#include <utl/bit.h>

#include "ledcube/Frame.h"
#include "ledcube/effect/random.h"

namespace ledcube {
namespace internal {
namespace {

using Bits = utl::Bit<uint8_t>;

constexpr uint8_t kColumns{kLedsPerSide * kLedsPerSide};
constexpr uint8_t kXBits{0x7u};
constexpr uint8_t kBitsOfX{3u};

}  // namespace

void Drops::Step() {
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

// A drop over a column of chance, waiting above the cube.
Drops::Drop Drops::Anew() {
  auto const column{static_cast<uint8_t>(EffectRandom().Below(kColumns))};
  auto const wait{static_cast<uint8_t>(
      EffectRandom().Below(internal::DropsSettings::kWaits))};
  return Drop{column, static_cast<uint8_t>(kAbove + wait)};
}

uint8_t Drops::XOf(Drop drop) {
  return Bits::ReadBitGroup(drop.column, kXBits);
}

uint8_t Drops::YOf(Drop drop) { return Bits::ShiftDown(drop.column, kBitsOfX); }

}  // namespace internal
}  // namespace ledcube
