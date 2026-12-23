// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/effect/LifeHistory.h"

#include <Utl.h>
#include <stdint.h>
#include <utl/bit.h>

#include "ledcube/Frame.h"
#include "ledcube/effect/random.h"

namespace ledcube {
namespace {

using Settings = internal::LifeHistorySettings;
using Bits = utl::Bit<uint8_t>;

// A cell's row or column and the one on each side of it.
constexpr uint8_t kAcross{3u};

// The coordinate `offset` - 1 from `coordinate`, wrapping around the edges.
uint8_t Beside(uint8_t coordinate, uint_fast8_t offset) {
  return static_cast<uint8_t>((coordinate + kLastCoordinate + offset) %
                              kLedsPerSide);
}

}  // namespace

namespace internal {

uint8_t NeighboursOf(Generation const& generation, uint8_t x, uint8_t y) {
  uint8_t living{0u};
  for (uint_fast8_t row{0u}; row < kAcross; row++) {
    uint8_t const cells{generation[Beside(y, row)]};
    for (uint_fast8_t column{0u}; column < kAcross; column++) {
      if (Bits::ReadBit(cells, Beside(x, column))) {
        living++;
      }
    }
  }
  if (Bits::ReadBit(generation[y], x)) {
    living--;
  }
  return living;
}

Generation Next(Generation const& generation) {
  Generation next{};
  for (uint_fast8_t row{0u}; row < kLedsPerSide; row++) {
    auto const y{static_cast<uint8_t>(row)};
    for (uint_fast8_t column{0u}; column < kLedsPerSide; column++) {
      auto const x{static_cast<uint8_t>(column)};
      bool const alive{Bits::ReadBit(generation[y], x)};
      uint16_t const rule{alive ? Settings::kLivesOnWith : Settings::kBornWith};
      bool const lives{
          utl::Bit<uint16_t>::ReadBit(rule, NeighboursOf(generation, x, y))};
      next[y] = Bits::WriteBit(next[y], x, lives);
    }
  }
  return next;
}

Generation GenerationOfChance() {
  Generation generation{};
  for (uint8_t& cells : generation) {
    for (uint_fast8_t x{0u}; x < kLedsPerSide; x++) {
      bool const alive{EffectRandom().Below(Settings::kAliveOneIn) == 0u};
      cells = Bits::WriteBit(cells, static_cast<uint8_t>(x), alive);
    }
  }
  return generation;
}

Generation Following(Generation const& now, Generation const& before) {
  Generation const next{Next(now)};
  bool const stands_still{(next == now) || (next == before)};
  return stands_still ? GenerationOfChance() : next;
}

}  // namespace internal

LifeHistory::LifeHistory(uint16_t milliseconds_per_step)
    : milliseconds_per_step_{milliseconds_per_step} {}

void LifeHistory::Step() {
  internal::Generation const newest{
      started_ ? internal::Following(layers_[0], layers_[1])
               : internal::GenerationOfChance()};
  for (uint_fast8_t z{kLastCoordinate}; z > 0u; z--) {
    layers_[z] = layers_[z - 1u];
  }
  layers_[0] = newest;
  started_ = true;
}

// Every row of every layer is written, so what it found is gone with no
// ClearVoxels().
void LifeHistory::Draw(Frame& frame) const {
  for (uint_fast8_t z{0u}; z < kLedsPerSide; z++) {
    for (uint_fast8_t y{0u}; y < kLedsPerSide; y++) {
      frame.SetVoxelsX(static_cast<uint8_t>(y), static_cast<uint8_t>(z),
                       layers_[z][y]);
    }
  }
}

}  // namespace ledcube
