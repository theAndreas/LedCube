// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/effect/LifeInSpace.h"

#include <Utl.h>
#include <stdint.h>
#include <utl/bit.h>

#include "ledcube/Frame.h"
#include "ledcube/effect/life.h"
#include "ledcube/effect/random.h"
#include "ledcube/graphics/rows.h"

namespace ledcube {
namespace {

using Settings = internal::LifeInSpaceSettings;

// Eight cells, each living with a chance of a half.
uint8_t HalfAlive() { return static_cast<uint8_t>(internal::EffectRandom()()); }

// Adds each cell along x of `cells`, as bits, to the count at its x.
void AddCells(uint8_t cells, internal::RowCounts& counts) {
  for (uint_fast8_t x{0u}; x < kLedsPerSide; x++) {
    if (utl::Bit<uint8_t>::ReadBit(cells, static_cast<uint8_t>(x))) {
      counts[x]++;
    }
  }
}

// Whether a cell lives in the next generation, by the rule of the settings.
bool LivesNext(bool alive, uint8_t neighbours) {
  uint8_t const from{alive ? Settings::kLivesOnFrom : Settings::kBornFrom};
  uint8_t const to{alive ? Settings::kLivesOnTo : Settings::kBornTo};
  return (neighbours >= from) && (neighbours <= to);
}

}  // namespace

namespace internal {

uint8_t RowOfChance() {
  uint8_t const quarter{
      utl::Bit<uint8_t>::ReadBitGroup(HalfAlive(), HalfAlive())};
  uint8_t const three_quarters{
      utl::Bit<uint8_t>::Combine(HalfAlive(), HalfAlive())};
  return utl::Bit<uint8_t>::ReadBitGroup(quarter, three_quarters);
}

RowCounts NeighboursOfRow(Frame const& generation, Voxel start) {
  // The living cells at each x of the nine rows about and in this one.
  RowCounts at_x{};
  for (uint_fast8_t layer{0u}; layer < kAcross; layer++) {
    uint8_t const z{Beside(start.z, layer)};
    for (uint_fast8_t row{0u}; row < kAcross; row++) {
      AddCells(generation.GetVoxelsX(Beside(start.y, row), z), at_x);
    }
  }
  RowCounts neighbours{};
  for (uint_fast8_t column{0u}; column < kLedsPerSide; column++) {
    auto const x{static_cast<uint8_t>(column)};
    uint8_t const itself{generation.GetVoxel(x, start.y, start.z)};
    neighbours[x] = static_cast<uint8_t>(at_x[Beside(x, 0u)] + at_x[x] +
                                         at_x[Beside(x, 2u)] - itself);
  }
  return neighbours;
}

Frame NextInSpace(Frame const& generation) {
  Frame next;
  WriteRows(next, [&generation](Voxel start) {
    uint8_t const cells{generation.GetVoxelsX(start.y, start.z)};
    RowCounts const neighbours{NeighboursOfRow(generation, start)};
    return RowWhere([cells, &neighbours](uint8_t x) {
      return LivesNext(utl::Bit<uint8_t>::ReadBit(cells, x), neighbours[x]);
    });
  });
  return next;
}

bool IsSame(Frame const& a, Frame const& b) {
  for (uint_fast8_t layer{0u}; layer < kLedsPerSide; layer++) {
    auto const z{static_cast<uint8_t>(layer)};
    for (uint_fast8_t row{0u}; row < kLedsPerSide; row++) {
      auto const y{static_cast<uint8_t>(row)};
      if (a.GetVoxelsX(y, z) != b.GetVoxelsX(y, z)) {
        return false;
      }
    }
  }
  return true;
}

}  // namespace internal

LifeInSpace::LifeInSpace(uint16_t milliseconds_per_step)
    : milliseconds_per_step_{milliseconds_per_step} {}

void LifeInSpace::Step() {
  Frame const next{internal::NextInSpace(cells_)};
  bool const is_over{(age_ == Settings::kMostGenerations) ||
                     internal::IsSame(next, cells_)};
  if (is_over) {
    internal::WriteRows(
        cells_, [](Voxel /*start*/) { return internal::RowOfChance(); });
    age_ = 1u;
  } else {
    cells_ = next;
    age_++;
  }
}

void LifeInSpace::Draw(Frame& frame) const { frame = cells_; }

}  // namespace ledcube
