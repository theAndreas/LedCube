// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/effect/Fire.h"

#include <Utl.h>
#include <stdint.h>
#include <utl/bit.h>

#include "ledcube/Frame.h"
#include "ledcube/effect/random.h"
#include "ledcube/picture/Picture.h"

namespace ledcube {
namespace {

using Settings = internal::FireSettings;

constexpr uint8_t kBottom{0u};
// The layer of a spark that is out: the embers' own, where no spark is drawn.
constexpr uint8_t kOut{kBottom};
constexpr uint8_t kFirstLayer{1u};

// The bits of a level of an ember, in its half of a byte.
constexpr uint8_t kBitsPerEmber{4u};
constexpr uint8_t kEmberMask{0x0Fu};

// A row of embers, each voxel lit with a chance of a half.
uint8_t EmbersOfChance() {
  return static_cast<uint8_t>(internal::EffectRandom()());
}

// The level of an ember: one of chance, 1 to kMaxLevel, where it is `lit`,
// else 0.
uint8_t LevelOfChance(bool lit) {
  if (!lit) {
    return 0u;
  }
  auto const above_one{
      static_cast<uint8_t>(internal::EffectRandom().Below(kMaxLevel))};
  return static_cast<uint8_t>(above_one + 1u);
}

// The level of a spark at `layer`, 1 to 7: the full level at layer 1, a level
// less at each layer above.
uint8_t SparkLevel(uint8_t layer) {
  return static_cast<uint8_t>(kMaxLevel + kFirstLayer - layer);
}

uint8_t CoordinateOfChance() {
  return static_cast<uint8_t>(internal::EffectRandom().Below(kLedsPerSide));
}

bool ComesIn() {
  return internal::EffectRandom().Below(Settings::kChanceToComeIn) == 0u;
}

// The layer of a spark a step after `layer`: out with a chance of `layer` in
// 8, else a layer higher, and out above the top.
uint8_t RisenOrOut(uint8_t layer) {
  bool const goes_out{internal::EffectRandom().Below(kLedsPerSide) < layer};
  auto const risen{static_cast<uint8_t>(layer + 1u)};
  bool const above_the_top{risen == kLedsPerSide};
  return (goes_out || above_the_top) ? kOut : risen;
}

}  // namespace

Fire::Fire(uint16_t milliseconds_per_step)
    : milliseconds_per_step_{milliseconds_per_step} {}

void Fire::Step() {
  LightEmbers();
  for (Voxel& spark : sparks_) {
    if (spark.z != kOut) {
      spark.z = RisenOrOut(spark.z);
    } else if (ComesIn()) {
      uint8_t const x{CoordinateOfChance()};
      uint8_t const y{CoordinateOfChance()};
      spark = Voxel{x, y, kFirstLayer};
    } else {
      // It stays out for this step.
    }
  }
}

void Fire::Draw(Frame& frame) const {
  frame.ClearVoxels();
  for (uint_fast8_t y{0u}; y < kLedsPerSide; y++) {
    for (uint_fast8_t x{0u}; x < kLedsPerSide; x++) {
      bool const lit{
          EmberAt(static_cast<uint8_t>(x), static_cast<uint8_t>(y)) != 0u};
      frame.WriteVoxel(static_cast<uint8_t>(x), static_cast<uint8_t>(y),
                       kBottom, lit);
    }
  }
  for (Voxel const& spark : sparks_) {
    if (spark.z != kOut) {
      frame.SetVoxel(spark.x, spark.y, spark.z);
    }
  }
}

void Fire::Draw(Picture& picture) const {
  picture.ClearVoxels();
  for (uint_fast8_t y{0u}; y < kLedsPerSide; y++) {
    for (uint_fast8_t x{0u}; x < kLedsPerSide; x++) {
      auto const ember_x{static_cast<uint8_t>(x)};
      auto const ember_y{static_cast<uint8_t>(y)};
      Pen const ember{EmberAt(ember_x, ember_y)};
      picture.SetVoxel(ember_x, ember_y, kBottom, ember);
    }
  }
  for (Voxel const& spark : sparks_) {
    if (spark.z != kOut) {
      picture.SetVoxel(spark.x, spark.y, spark.z, Pen{SparkLevel(spark.z)});
    }
  }
}

// Lights each ember with a chance of a half, at a level of chance.
void Fire::LightEmbers() {
  for (uint_fast8_t y{0u}; y < kLedsPerSide; y++) {
    uint8_t const lit{EmbersOfChance()};
    for (uint_fast8_t byte_in_row{0u}; byte_in_row < kEmberBytesPerRow;
         byte_in_row++) {
      auto const x{static_cast<uint8_t>(byte_in_row * kEmbersPerByte)};
      uint8_t const even{LevelOfChance(utl::Bit<uint8_t>::ReadBit(lit, x))};
      uint8_t const odd{LevelOfChance(
          utl::Bit<uint8_t>::ReadBit(lit, static_cast<uint8_t>(x + 1u)))};
      auto const index{
          static_cast<uint8_t>((y * kEmberBytesPerRow) + byte_in_row)};
      embers_[index] = utl::Bit<uint8_t>::Combine(
          even, utl::Bit<uint8_t>::ShiftUp(odd, kBitsPerEmber));
    }
  }
}

uint8_t Fire::EmberAt(uint8_t x, uint8_t y) const {
  auto const index{
      static_cast<uint8_t>((y * kEmberBytesPerRow) + (x / kEmbersPerByte))};
  uint8_t const two_embers{embers_[index]};
  auto const position{
      static_cast<uint8_t>((x % kEmbersPerByte) * kBitsPerEmber)};
  return utl::Bit<uint8_t>::ReadBitGroup(two_embers, kEmberMask, position);
}

}  // namespace ledcube
