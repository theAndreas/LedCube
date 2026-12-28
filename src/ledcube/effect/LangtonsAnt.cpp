// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/effect/LangtonsAnt.h"

#include <Utl.h>
#include <stdint.h>
#include <utl/bit.h>

#include "ledcube/Frame.h"
#include "ledcube/effect/random.h"
#include "ledcube/effect/way.h"
#include "ledcube/graphics/point.h"

namespace ledcube {
namespace {

using internal::Ant;
using internal::kAxes;
using internal::kWaysPerAxis;

// The way along an axis upward has its lowest bit clear, the way back set.
constexpr uint8_t kBackwardBit{0u};

constexpr bool IsBackward(uint8_t way) {
  return utl::Bit<uint8_t>::ReadBit(way, kBackwardBit);
}

constexpr uint8_t OppositeOf(uint8_t way) {
  return utl::Bit<uint8_t>::ToggleBit(way, kBackwardBit);
}

// On a voxel of chance of a face of chance; which way it looks at first follows
// from the face.
Ant AntOfChance() {
  uint8_t const outward{internal::DrawnBelow(internal::kWays)};
  auto const across{static_cast<uint8_t>(outward / kWaysPerAxis)};
  auto const along{static_cast<uint8_t>((across + 1u) % kAxes)};
  internal::Point point{};
  for (uint8_t& coordinate : point) {
    coordinate = internal::DrawnBelow(kLedsPerSide);
  }
  point[across] = IsBackward(outward) ? uint8_t{0u} : kLastCoordinate;
  return Ant{Voxel{point[0u], point[1u], point[2u]},
             static_cast<uint8_t>(along * kWaysPerAxis), outward};
}

}  // namespace

namespace internal {

uint8_t RightOf(Ant const& ant) {
  auto const out{static_cast<uint8_t>(ant.outward / kWaysPerAxis)};
  auto const ahead{static_cast<uint8_t>(ant.ahead / kWaysPerAxis)};
  // The third axis; upward along it where the two follow each other as x, y, z
  // and x again do, and each way turned back turns it back.
  auto const axis{static_cast<uint8_t>(kAxes - out - ahead)};
  bool const in_order{((out + 1u) % kAxes) == ahead};
  bool const alike{IsBackward(ant.outward) == IsBackward(ant.ahead)};
  auto const upward{static_cast<uint8_t>(axis * kWaysPerAxis)};
  return (in_order == alike) ? upward : OppositeOf(upward);
}

Ant Crawled(Ant const& ant) {
  Voxel const next{NextOn(ant.ahead, ant.voxel)};
  if (IsInside(next)) {
    return Ant{next, ant.ahead, ant.outward};
  }
  // Over the edge: down the next face, whose way out is where it looked.
  uint8_t const down{OppositeOf(ant.outward)};
  return Ant{NextOn(down, ant.voxel), down, ant.ahead};
}

}  // namespace internal

LangtonsAnt::LangtonsAnt(uint16_t milliseconds_per_step)
    : milliseconds_per_step_{milliseconds_per_step} {}

void LangtonsAnt::Step() {
  if (IsDone()) {
    return;
  }
  step_++;
  if (step_ == 1u) {
    ant_ = AntOfChance();
    return;
  }
  Voxel const here{ant_.voxel};
  bool const is_lit{pattern_.GetVoxel(here.x, here.y, here.z) != 0u};
  pattern_.WriteVoxel(here.x, here.y, here.z, !is_lit);
  uint8_t const right{internal::RightOf(ant_)};
  ant_.ahead = is_lit ? OppositeOf(right) : right;
  ant_ = internal::Crawled(ant_);
}

void LangtonsAnt::Draw(Frame& frame) const {
  frame = pattern_;
  if (step_ > 0u) {
    frame.SetVoxel(ant_.voxel.x, ant_.voxel.y, ant_.voxel.z);
  }
}

bool LangtonsAnt::IsDone() const {
  return step_ == internal::LangtonsAntSettings::kSteps;
}

}  // namespace ledcube
