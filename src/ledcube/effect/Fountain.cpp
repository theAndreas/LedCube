// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/effect/Fountain.h"

#include <stdint.h>

#include "ledcube/Frame.h"
#include "ledcube/effect/random.h"
#include "ledcube/math/sine.h"

namespace ledcube {
namespace {

using Settings = internal::FountainSettings;

// The parts of a voxel in which a drop moves, as those of BouncingBall.
constexpr int16_t kPartsPerVoxel{64};
// The central axis, between the voxels 3 and 4, and the half voxel a drop
// starts from it, so that it starts in the voxel on its side.
constexpr int16_t kMiddle{(kLedsPerSide / 2) * kPartsPerVoxel};
constexpr int16_t kHalfVoxel{kPartsPerVoxel / 2};

/*
 * The fastest rise and the widest spread: a drop of rise v rises
 * v * (v - 1) / 2 parts and is drawn for 2v steps, its age 0 to 2v - 1.
 */
constexpr uint32_t kFastestRise{Settings::kSlowestRise + Settings::kRises - 1u};
constexpr uint32_t kWidestSpread{Settings::kNarrowestSpread +
                                 Settings::kSpreads - 1u};
// The height of the cube, the start of a drop and the way from it to a wall.
constexpr uint32_t kCubeHeight{uint32_t{kLedsPerSide} * kPartsPerVoxel};
constexpr uint32_t kStartAside{kHalfVoxel};
constexpr uint32_t kToTheWall{kMiddle};
static_assert(((kFastestRise * (kFastestRise - 1u)) / 2u) < kCubeHeight,
              "the highest drop stays below the top");
static_assert((kStartAside + (kWidestSpread * ((2u * kFastestRise) - 1u))) <
                  kToTheWall,
              "the widest drop lands within the walls");
// The drop before is shot up anew at an age of twice its rise.
static_assert(Settings::kStagger < (2u * kFastestRise),
              "a stagger that the drop before reaches");

/*
 * The height of `drop` in parts: its speed a step is its rise less the steps
 * so far, so the sum of the speeds of its age. At most 31 * 61, 1891, within
 * an int of 16 bits (T-19).
 */
int_fast16_t HeightOf(internal::FountainDrop drop) {
  auto const risen{static_cast<int_fast16_t>(drop.rise * drop.age)};
  auto const fallen{static_cast<int_fast16_t>((drop.age * (drop.age + 1)) / 2)};
  return static_cast<int_fast16_t>(risen - fallen);
}

/*
 * The coordinate of a drop `distance` parts from the central axis, along x by
 * the cosine of its angle as `wave`, or along y by the sine. The distance at
 * most 215, so the product at most 215 * 127, within an int of 16 bits, and
 * the coordinate 41 to 471 parts, within the cube.
 *
 * Reckoned in parts of 1/127 from the cube's edge, 5207 to 59817, within 16
 * bits unsigned, so that one division rounds down rather than toward zero: a
 * drop a fraction of a part below an axis lies in the voxel below it.
 */
uint8_t CoordinateAlong(int8_t wave, int_fast16_t distance) {
  constexpr uint16_t kMiddleInWaveParts{kMiddle * internal::kWavePeak};
  constexpr uint16_t kVoxelInWaveParts{kPartsPerVoxel * internal::kWavePeak};
  auto const aside{static_cast<int_fast16_t>(distance * wave)};
  // Unsigned, as the middle and an offset toward the far wall overflow an int
  // of 16 bits; an offset toward the near wall wraps back into range.
  uint16_t from_edge{kMiddleInWaveParts};
  from_edge += static_cast<uint16_t>(aside);
  return static_cast<uint8_t>(from_edge / kVoxelInWaveParts);
}

}  // namespace

namespace internal {

uint8_t StepsOfFlight(FountainDrop drop) {
  return static_cast<uint8_t>(2u * drop.rise);
}

Voxel PositionOf(FountainDrop drop) {
  auto const distance{
      static_cast<int_fast16_t>((drop.spread * drop.age) + kHalfVoxel)};
  uint8_t const x{CoordinateAlong(Cosine(drop.angle), distance)};
  uint8_t const y{CoordinateAlong(Sine(drop.angle), distance)};
  auto const z{static_cast<uint8_t>(HeightOf(drop) / kPartsPerVoxel)};
  return Voxel{x, y, z};
}

FountainDrop ShotUp() {
  auto const angle{static_cast<uint8_t>(EffectRandom()())};
  auto const rise{static_cast<uint8_t>(Settings::kSlowestRise +
                                       EffectRandom().Below(Settings::kRises))};
  auto const spread{static_cast<uint8_t>(
      Settings::kNarrowestSpread + EffectRandom().Below(Settings::kSpreads))};
  return FountainDrop{angle, rise, spread, 0u};
}

FountainDrop Flown(FountainDrop drop) {
  FountainDrop older{drop};
  older.age++;
  if (older.age == StepsOfFlight(older)) {
    return ShotUp();
  }
  return older;
}

}  // namespace internal

Fountain::Fountain(uint16_t milliseconds_per_step)
    : milliseconds_per_step_{milliseconds_per_step} {}

void Fountain::Step() {
  for (uint_fast8_t index{0u}; index < Settings::kDrops; index++) {
    internal::FountainDrop& drop{drops_[index]};
    if (drop.rise != 0u) {
      drop = internal::Flown(drop);
    } else if (IsDueToStart(static_cast<uint8_t>(index))) {
      drop = internal::ShotUp();
    } else {
      // It waits for the drop before.
    }
  }
}

void Fountain::Draw(Frame& frame) const {
  frame.ClearVoxels();
  for (internal::FountainDrop const& drop : drops_) {
    if (drop.rise != 0u) {
      Voxel const voxel{internal::PositionOf(drop)};
      frame.SetVoxel(voxel.x, voxel.y, voxel.z);
    }
  }
}

// The first drop is shot up at the first step, each other once the one before
// has flown Settings::kStagger steps.
bool Fountain::IsDueToStart(uint8_t index) const {
  if (index == 0u) {
    return true;
  }
  internal::FountainDrop const& before{drops_[index - 1u]};
  return (before.rise != 0u) && (before.age >= Settings::kStagger);
}

}  // namespace ledcube
