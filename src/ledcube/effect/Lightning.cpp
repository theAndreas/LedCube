// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/effect/Lightning.h"

#include <Utl.h>
#include <avr/pgmspace.h>
#include <stdint.h>
#include <utl/array.h>
#include <utl/bit.h>
#include <utl/flash_span.h>

#include "ledcube/Frame.h"
#include "ledcube/effect/random.h"
#include "ledcube/graphics/draw.h"

namespace ledcube {
namespace {

constexpr uint8_t kSteps{10u};
// The steps after which the bolt is lit: 1, 2 and 4, a bit each.
constexpr uint16_t kLitSteps{0x16u};
// The layer of each point, from the top down.
constexpr utl::array<uint8_t, 5u> kLayers PROGMEM{{7u, 5u, 3u, 1u, 0u}};
// The first point among x and y 2 to 5; each next one up to 2 aside.
constexpr uint32_t kStarts{4u};
constexpr uint8_t kFirstStart{2u};
constexpr uint32_t kTurns{5u};
constexpr int_fast16_t kFarthestTurn{2};

uint8_t TurnedFrom(uint8_t from) {
  auto const turn{
      static_cast<int_fast16_t>(internal::EffectRandom().Below(kTurns))};
  auto const to{static_cast<int_fast16_t>(from + turn - kFarthestTurn)};
  if (to < 0) {
    return 0u;
  }
  return (to > kLastCoordinate) ? kLastCoordinate : static_cast<uint8_t>(to);
}

}  // namespace

void Lightning::Step() {
  if (IsDone()) {
    return;
  }
  // At the first step, not in the constructor, so that a Playlist that holds
  // it is made when compiling (M-5).
  if (steps_ == 0u) {
    Strike();
  }
  steps_ = static_cast<uint8_t>(steps_ + 1u);
}

void Lightning::Draw(Frame& frame) const {
  frame.ClearVoxels();
  bool const lit{utl::Bit<uint16_t>::ReadBit(kLitSteps, steps_)};
  if (!lit) {
    return;
  }
  utl::flash_span<uint8_t> const layers{kLayers};
  for (uint_fast8_t i{0u}; i < (kPoints - 1u); i++) {
    Voxel const from{xs_[i], ys_[i], layers[i]};
    Voxel const to{xs_[i + 1u], ys_[i + 1u], layers[i + 1u]};
    // Cannot fail: every point lies within the cube.
    DrawLine(frame, from, to);
  }
}

bool Lightning::IsDone() const { return steps_ == kSteps; }

void Lightning::Strike() {
  static_assert(kLayers.size() == kPoints, "a layer for each point");
  xs_[0] = static_cast<uint8_t>(kFirstStart +
                                internal::EffectRandom().Below(kStarts));
  ys_[0] = static_cast<uint8_t>(kFirstStart +
                                internal::EffectRandom().Below(kStarts));
  for (uint_fast8_t i{1u}; i < kPoints; i++) {
    xs_[i] = TurnedFrom(xs_[i - 1u]);
    ys_[i] = TurnedFrom(ys_[i - 1u]);
  }
}

}  // namespace ledcube
