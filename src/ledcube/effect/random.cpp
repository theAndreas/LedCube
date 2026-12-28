// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/effect/random.h"

#include <stdint.h>

#include "ledcube/graphics/VoxelOrder.h"
#include "ledcube/math/Xorshift32.h"

namespace ledcube {
namespace {

constexpr uint32_t kSeedUntilGiven{1u};

}  // namespace

void SeedEffects(uint32_t seed) { internal::EffectRandom() = Xorshift32{seed}; }

namespace internal {

// A static of a function, initialized when compiling, so with no guard, and
// linked only into a sketch that calls it.
Xorshift32& EffectRandom() {
  static Xorshift32 generator{kSeedUntilGiven};
  return generator;
}

uint8_t DrawnBelow(uint32_t bound) {
  return static_cast<uint8_t>(EffectRandom().Below(bound));
}

bool HappensOneIn(uint32_t chances) { return DrawnBelow(chances) == 0u; }

VoxelOrder OrderOfChance() {
  // The states an order starts at, 1 to 511.
  constexpr uint32_t kStarts{kVoxelsInOrder - 1u};
  return VoxelOrder{static_cast<uint16_t>(EffectRandom().Below(kStarts) + 1u)};
}

}  // namespace internal
}  // namespace ledcube
