// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/effect/WanderingLine.h"

#include <Utl.h>
#include <stdint.h>
#include <utl/clamp.h>

#include "ledcube/Frame.h"
#include "ledcube/effect/random.h"
#include "ledcube/text/glyph.h"
#include "ledcube/text/ring.h"

namespace ledcube {
namespace {

using Settings = internal::WanderingLineSettings;

static_assert(Settings::kLength < internal::kRingLength,
              "the head does not run into the tail");

// The height the line starts at.
constexpr uint8_t kFirstHeight{3u};
constexpr uint32_t kWays{3u};

// The height beside `height` by chance, a voxel lower or higher or the same,
// kept within the cube.
uint8_t HeightBeside(uint8_t height) {
  auto const way{static_cast<int8_t>(internal::EffectRandom().Below(kWays))};
  auto const beside{static_cast<int8_t>((height + way) - 1)};
  return static_cast<uint8_t>(
      utl::Clamp(beside, int8_t{0}, static_cast<int8_t>(kLastCoordinate)));
}

}  // namespace

WanderingLine::WanderingLine(uint16_t milliseconds_per_step)
    : milliseconds_per_step_{milliseconds_per_step} {}

void WanderingLine::Step() {
  uint8_t const last{(length_ == 0u) ? kFirstHeight : heights_[0]};
  for (uint_fast8_t i{Settings::kLength - 1u}; i > 0u; i--) {
    heights_[i] = heights_[i - 1u];
  }
  heights_[0] = HeightBeside(last);
  head_ = static_cast<uint8_t>((head_ + 1u) % internal::kRingLength);
  if (length_ < Settings::kLength) {
    length_++;
  }
}

void WanderingLine::Draw(Frame& frame) const {
  frame.ClearVoxels();
  for (uint_fast8_t i{0u}; i < length_; i++) {
    auto const index{static_cast<uint8_t>(
        ((head_ + internal::kRingLength) - i) % internal::kRingLength)};
    internal::ColumnAt const at{internal::ColumnOnRing(index)};
    frame.SetVoxel(at.x, at.y, heights_[i]);
  }
}

}  // namespace ledcube
