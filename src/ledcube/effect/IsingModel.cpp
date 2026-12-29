// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/effect/IsingModel.h"

#include <Utl.h>
#include <stdint.h>
#include <utl/bit.h>

#include "ledcube/Frame.h"
#include "ledcube/effect/random.h"
#include "ledcube/effect/way.h"
#include "ledcube/graphics/VoxelOrder.h"

namespace ledcube {
namespace {

using Settings = internal::IsingModelSettings;

constexpr uint16_t kStepsPerRound{Settings::kColdSteps + Settings::kHotSteps};

// A voxel and a way from it, 0 to 7, of which 0 to 5 are ways.
struct Try {
  Voxel from;
  uint8_t way;
};

/*
 * The try that the lowest 12 bits of `number` pick, 3 for each coordinate and
 * the way: one number of the generator is enough for a try, of which there are
 * many in a step.
 */
Try ToTry(uint16_t number) {
  constexpr uint16_t kPerY{kLedsPerSide};
  constexpr uint16_t kPerZ{kPerY * kLedsPerSide};
  constexpr uint16_t kPerWay{kPerZ * kLedsPerSide};
  return Try{Voxel{static_cast<uint8_t>(number % kLedsPerSide),
                   static_cast<uint8_t>((number / kPerY) % kLedsPerSide),
                   static_cast<uint8_t>((number / kPerZ) % kLedsPerSide)},
             static_cast<uint8_t>((number / kPerWay) % kLedsPerSide)};
}

bool IsLitAt(Frame const& frame, Voxel voxel) {
  return frame.GetVoxel(voxel.x, voxel.y, voxel.z) != 0u;
}

// The chance, in 256ths, that a voxel moves in the cold that loses `lost`
// neighbours by it.
uint8_t ChanceInTheCold(uint8_t lost) {
  constexpr uint8_t kAlways{255u};
  uint8_t chance{kAlways};
  for (uint_fast8_t i{0u}; i < lost; i++) {
    chance = static_cast<uint8_t>(chance / Settings::kMovesOneIn);
  }
  return chance;
}

// A lit voxel, and the dark place beside it that it may move to.
struct Move {
  Voxel from;
  Voxel to;
};

// The neighbours that the voxel loses by `move`, 0 where it gains some.
uint8_t LostBy(Frame const& frame, Move const& move) {
  uint8_t const before{internal::LitBeside(frame, move.from)};
  // Without itself, which is beside `to` until it moves.
  auto const after{
      static_cast<uint8_t>(internal::LitBeside(frame, move.to) - 1u)};
  return (after >= before) ? uint8_t{0u} : static_cast<uint8_t>(before - after);
}

// Moves the lit one of two voxels beside each other to the place of the dark
// one, where there are such and chance has it.
void TryToMove(Frame& frame, uint32_t number, bool is_hot) {
  constexpr uint8_t kHighestByte{24u};
  Try const attempt{ToTry(static_cast<uint16_t>(number))};
  if (attempt.way >= internal::kWays) {
    return;
  }
  Voxel const beside{internal::NextOn(attempt.way, attempt.from)};
  if (!internal::IsInside(beside)) {
    return;
  }
  bool const is_lit{IsLitAt(frame, attempt.from)};
  if (is_lit == IsLitAt(frame, beside)) {
    return;
  }
  Move const move{is_lit ? Move{attempt.from, beside}
                         : Move{beside, attempt.from}};
  auto const drawn{static_cast<uint8_t>(
      utl::Bit<uint32_t>::ShiftDown(number, kHighestByte))};
  if (is_hot || (drawn < ChanceInTheCold(LostBy(frame, move)))) {
    frame.ClearVoxel(move.from.x, move.from.y, move.from.z);
    frame.SetVoxel(move.to.x, move.to.y, move.to.z);
  }
}

// Lights the voxels of `frame`, a dark one, at places of chance.
void Spread(Frame& frame) {
  internal::VoxelOrder order{internal::OrderOfChance()};
  for (uint_fast8_t i{0u}; i < Settings::kLitVoxels; i++) {
    Voxel const place{order.Next()};
    frame.SetVoxel(place.x, place.y, place.z);
  }
}

}  // namespace

IsingModel::IsingModel(uint16_t milliseconds_per_step)
    : milliseconds_per_step_{milliseconds_per_step} {}

void IsingModel::Step() {
  if (step_ == 0u) {
    Spread(voxels_);
  }
  bool const is_hot{step_ > Settings::kColdSteps};
  for (uint_fast16_t i{0u}; i < Settings::kTriesPerStep; i++) {
    TryToMove(voxels_, internal::EffectRandom()(), is_hot);
  }
  step_ = static_cast<uint16_t>((step_ % kStepsPerRound) + 1u);
}

void IsingModel::Draw(Frame& frame) const { frame = voxels_; }

}  // namespace ledcube
