// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/effect/Equalizer.h"

#include <Utl.h>
#include <stdint.h>
#include <utl/bit.h>
#include <utl/min_max.h>

#include "ledcube/Frame.h"
#include "ledcube/effect/random.h"
#include "ledcube/math/Xorshift32.h"

namespace ledcube {
namespace {

// The heights of chance, 0 to 8.
constexpr uint32_t kHeights{kLedsPerSide + 1u};
// A bar is 2 columns wide each way; 4 of them along x.
constexpr uint8_t kWidth{2u};
constexpr uint8_t kBarsAlongX{kLedsPerSide / kWidth};

// The lower of two heights of chance.
uint8_t DrawnHeight() {
  auto const one{
      static_cast<uint8_t>(internal::EffectRandom().Below(kHeights))};
  auto const other{
      static_cast<uint8_t>(internal::EffectRandom().Below(kHeights))};
  return utl::Min(one, other);
}

uint8_t SprungFrom(uint8_t height) {
  uint8_t const drawn{DrawnHeight()};
  if (drawn > height) {
    return drawn;
  }
  return (height > 0u) ? static_cast<uint8_t>(height - 1u) : 0u;
}

}  // namespace

Equalizer::Equalizer(uint16_t milliseconds_per_step)
    : milliseconds_per_step_{milliseconds_per_step} {}

void Equalizer::Step() {
  for (uint8_t& height : heights_) {
    height = SprungFrom(height);
  }
}

// Each of the 64 columns belongs to a bar, so drawing every bar writes the
// whole frame: what it found is darkened with no ClearVoxels().
void Equalizer::Draw(Frame& frame) const {
  static_assert((kBars * kWidth * kWidth) == (kLedsPerSide * kLedsPerSide),
                "the bars cover every column");
  for (uint_fast8_t bar{0u}; bar < kBars; bar++) {
    auto const x{static_cast<uint8_t>((bar % kBarsAlongX) * kWidth)};
    auto const y{static_cast<uint8_t>((bar / kBarsAlongX) * kWidth)};
    // The lowest `height` layers: the bit above them less one, in 16 bits
    // for a height of 8.
    auto const above{utl::Bit<uint16_t>::ToMask(heights_[bar])};
    auto const column{static_cast<uint8_t>(above - 1u)};
    frame.SetVoxelsZ(x, y, column);
    frame.SetVoxelsZ(static_cast<uint8_t>(x + 1u), y, column);
    frame.SetVoxelsZ(x, static_cast<uint8_t>(y + 1u), column);
    frame.SetVoxelsZ(static_cast<uint8_t>(x + 1u), static_cast<uint8_t>(y + 1u),
                     column);
  }
}

}  // namespace ledcube
