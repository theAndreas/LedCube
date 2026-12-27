// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/effect/random.h"

#include <stdint.h>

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

}  // namespace internal
}  // namespace ledcube
