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
#include "ledcube/math/clamp.h"

namespace ledcube {
namespace {

using Settings = internal::LightningSettings;

// The layer of each point, from the top down.
constexpr utl::array<uint8_t, 5u> kLayers PROGMEM{{7u, 5u, 3u, 1u, 0u}};

uint8_t TurnedFrom(uint8_t from) {
  auto const turn{static_cast<int_fast16_t>(
      internal::EffectRandom().Below(Settings::kTurns))};
  auto const to{
      static_cast<int_fast16_t>(from + turn - Settings::kFarthestTurn)};
  return static_cast<uint8_t>(
      internal::Clamp(to, int_fast16_t{0}, int_fast16_t{kLastCoordinate}));
}

}  // namespace

Lightning::Lightning(uint16_t milliseconds_per_step)
    : milliseconds_per_step_{milliseconds_per_step} {}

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
  bool const lit{utl::Bit<uint16_t>::ReadBit(Settings::kLitSteps, steps_)};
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

bool Lightning::IsDone() const { return steps_ == Settings::kSteps; }

void Lightning::Strike() {
  static_assert(kLayers.size() == kPoints, "a layer for each point");
  xs_[0] =
      static_cast<uint8_t>(Settings::kFirstStart +
                           internal::EffectRandom().Below(Settings::kStarts));
  ys_[0] =
      static_cast<uint8_t>(Settings::kFirstStart +
                           internal::EffectRandom().Below(Settings::kStarts));
  for (uint_fast8_t i{1u}; i < kPoints; i++) {
    xs_[i] = TurnedFrom(xs_[i - 1u]);
    ys_[i] = TurnedFrom(ys_[i - 1u]);
  }
}

}  // namespace ledcube
