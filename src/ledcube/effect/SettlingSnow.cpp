// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/effect/SettlingSnow.h"

#include <Utl.h>
#include <stdint.h>
#include <utl/all_any_of.h>
#include <utl/bit.h>

#include "ledcube/Frame.h"
#include "ledcube/effect/random.h"

namespace ledcube {
namespace {

constexpr uint8_t kColumns{kLedsPerSide * kLedsPerSide};
// The height of a flake just above the cube, which comes in at the next step.
constexpr uint8_t kJustAbove{kLedsPerSide};
// The steps a flake that comes anew waits above the cube, 0 to 3.
constexpr uint32_t kWaits{4u};

// A column's height in the low or the high half of its byte.
constexpr uint8_t kBitsPerHeight{4u};
constexpr uint8_t kHeightMask{0x0Fu};
// Both columns of a byte full and empty.
constexpr uint8_t kBothFull{utl::Bit<uint8_t>::Combine(
    utl::Bit<uint8_t>::ShiftUp(kLedsPerSide, kBitsPerHeight), kLedsPerSide)};
constexpr uint8_t kBothEmpty{0u};

/*
 * A wind turns to a direction of chance with a chance of 1 in 32 a step, one
 * time in four to the one it had, so that it blows some 43 steps, 3.4 s, one
 * way; it drifts a flake at half of its steps.
 */
constexpr uint32_t kTurnsOneIn{32u};
constexpr uint8_t kWinds{4u};
constexpr uint32_t kDriftsOneIn{2u};

// The highest a flake is, waiting above the cube.
constexpr uint8_t kHighest{kJustAbove + kWaits - 1u};

// The snow sinks a layer each 4 steps once the cube is full, 320 ms.
constexpr uint8_t kStepsPerLayerSunk{4u};

uint8_t ShiftOf(uint8_t column) {
  return static_cast<uint8_t>((column % 2u) * kBitsPerHeight);
}

// A layer of `column`, in its half of the byte.
uint8_t LayerOf(uint8_t column) {
  return utl::Bit<uint8_t>::ToMask(ShiftOf(column));
}

uint8_t XOf(uint8_t column) {
  return static_cast<uint8_t>(column % kLedsPerSide);
}

uint8_t YOf(uint8_t column) {
  return static_cast<uint8_t>(column / kLedsPerSide);
}

bool IsChance(uint32_t one_in) {
  return internal::EffectRandom().Below(one_in) == 0u;
}

// The column beside another that a wind blows to, and whether it lies
// within the cube.
struct Beside {
  bool inside;
  uint8_t column;
};

Beside BesideOf(uint8_t column, internal::Wind wind) {
  uint_fast8_t const x{XOf(column)};
  uint_fast8_t const y{YOf(column)};
  Beside beside{false, column};
  if (wind == internal::Wind::kPlusX) {
    beside = Beside{x < (kLedsPerSide - 1u), static_cast<uint8_t>(column + 1u)};
  } else if (wind == internal::Wind::kMinusX) {
    beside = Beside{x > 0u, static_cast<uint8_t>(column - 1u)};
  } else if (wind == internal::Wind::kPlusY) {
    beside = Beside{y < (kLedsPerSide - 1u),
                    static_cast<uint8_t>(column + kLedsPerSide)};
  } else {
    beside = Beside{y > 0u, static_cast<uint8_t>(column - kLedsPerSide)};
  }
  return beside;
}

}  // namespace

namespace internal {

uint8_t SnowPile::HeightOf(uint8_t column) const {
  uint8_t const both{heights_[column / 2u]};
  return utl::Bit<uint8_t>::ReadBitGroup(both, kHeightMask, ShiftOf(column));
}

void SnowPile::Heap(uint8_t column) {
  uint8_t const height{HeightOf(column)};
  if (height < kLedsPerSide) {
    uint8_t& both{heights_[column / 2u]};
    both = static_cast<uint8_t>(both + LayerOf(column));
  }
}

// A column above 0 loses a layer; as each half of a byte is lowered on its
// own, no borrow runs from the high half into the low.
void SnowPile::Sink() {
  for (uint_fast8_t index{0u}; index < kColumns; index++) {
    auto const column{static_cast<uint8_t>(index)};
    if (HeightOf(column) != 0u) {
      uint8_t& both{heights_[column / 2u]};
      both = static_cast<uint8_t>(both - LayerOf(column));
    }
  }
}

bool SnowPile::IsFull() const {
  return utl::all_of(heights_.begin(), heights_.end(),
                     [](uint8_t both) { return both == kBothFull; });
}

bool SnowPile::IsEmpty() const {
  return utl::all_of(heights_.begin(), heights_.end(),
                     [](uint8_t both) { return both == kBothEmpty; });
}

Flake Anew() {
  auto const column{static_cast<uint8_t>(EffectRandom().Below(kColumns))};
  auto const height{
      static_cast<uint8_t>(kJustAbove + EffectRandom().Below(kWaits))};
  return Flake{column, height};
}

// A flake just above a full column cannot land, as there is no room, so it
// moves above another of chance and tries again at the next step.
Flake Fallen(Flake flake, Wind wind, bool drifts, SnowPile& pile) {
  bool const on_the_bottom{flake.height == 0u};
  auto const below{static_cast<uint8_t>(flake.height - 1u)};
  if (flake.height > kJustAbove) {
    return Flake{flake.column, below};
  }
  bool const room_below{!on_the_bottom &&
                        (pile.HeightOf(flake.column) <= below)};
  if (room_below) {
    Beside const beside{BesideOf(flake.column, wind)};
    bool const room_beside{drifts && beside.inside &&
                           (pile.HeightOf(beside.column) <= below)};
    return Flake{room_beside ? beside.column : flake.column, below};
  }
  if (flake.height == kJustAbove) {
    auto const other{static_cast<uint8_t>(EffectRandom().Below(kColumns))};
    return Flake{other, kJustAbove};
  }
  pile.Heap(flake.column);
  return Anew();
}

Wind Turned(Wind wind) {
  Wind turned{wind};
  if (IsChance(kTurnsOneIn)) {
    turned = static_cast<Wind>(EffectRandom().Below(kWinds));
  }
  return turned;
}

/*
 * A flake moves only down, or comes anew above the cube once it lands, so
 * the flakes are taken by their heights at the start of the step, layer by
 * layer from the bottom, and each that has fallen is marked, so that one
 * that came anew is not moved again in the same step.
 */
void LetFall(SnowFlakes& flakes, Wind wind, SnowPile& pile) {
  uint16_t fallen{0u};
  for (uint_fast8_t height{0u}; height <= kHighest; height++) {
    for (uint_fast8_t index{0u}; index < kSnowFlakes; index++) {
      auto const position{static_cast<uint8_t>(index)};
      bool const due{(flakes[index].height == height) &&
                     !utl::Bit<uint16_t>::ReadBit(fallen, position)};
      if (due) {
        bool const drifts{IsChance(kDriftsOneIn)};
        flakes[index] = Fallen(flakes[index], wind, drifts, pile);
        fallen = utl::Bit<uint16_t>::SetBit(fallen, position);
      }
    }
  }
}

}  // namespace internal

void SettlingSnow::Step() {
  if (!started_) {
    for (internal::Flake& flake : flakes_) {
      flake = internal::Anew();
    }
    started_ = true;
  } else if ((melting_ != 0u) || pile_.IsFull()) {
    Melt();
  } else {
    Snow();
  }
}

void SettlingSnow::Snow() {
  wind_ = internal::Turned(wind_);
  internal::LetFall(flakes_, wind_, pile_);
}

// Once sunk away, it stays dark and counts no further, so that it stays done.
void SettlingSnow::Melt() {
  if (!pile_.IsEmpty()) {
    melting_++;
    if ((melting_ % kStepsPerLayerSunk) == 0u) {
      pile_.Sink();
    }
  }
}

void SettlingSnow::Draw(Frame& frame) const {
  frame.ClearVoxels();
  for (uint_fast8_t index{0u}; index < kColumns; index++) {
    auto const column{static_cast<uint8_t>(index)};
    // The layers below the height, as the mask of the one at it less 1; of
    // 16 bits, as a full column's is bit 8.
    uint16_t const above{utl::Bit<uint16_t>::ToMask(pile_.HeightOf(column))};
    auto const layers{static_cast<uint8_t>(above - 1u)};
    frame.SetVoxelsZ(XOf(column), YOf(column), layers);
  }
  // Before the first step the flakes lie nowhere; once the cube is full,
  // all wait above it.
  if (started_) {
    for (internal::Flake const& flake : flakes_) {
      if (flake.height < kJustAbove) {
        frame.SetVoxel(XOf(flake.column), YOf(flake.column), flake.height);
      }
    }
  }
}

bool SettlingSnow::IsDone() const {
  return (melting_ != 0u) && pile_.IsEmpty();
}

}  // namespace ledcube
