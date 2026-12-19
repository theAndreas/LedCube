// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later
//
// What the tests of test/unit/ledcube/effect/FountainTest.cpp share.

#ifndef LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_EFFECT_FOUNTAINFIXTURE_H_
#define LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_EFFECT_FOUNTAINFIXTURE_H_

#include <Utl.h>
#include <gtest/gtest.h>
#include <stdint.h>
#include <utl/bit.h>

#include <algorithm>
#include <vector>

#include "ledcube/Frame.h"
#include "ledcube/effect/Fountain.h"
#include "ledcube/effect/random.h"
#include "test/support/frames.h"

namespace ledcube {

inline void StepBy(Fountain& fountain, uint16_t steps) {
  for (uint16_t i{0u}; i < steps; i++) {
    fountain.Step();
  }
}

// The voxels lit in `frame`, by layers, rows and columns.
inline std::vector<Voxel> LitVoxels(Frame const& frame) {
  constexpr uint16_t kVoxels{kLedsPerSide * kLedsPerSide * kLedsPerSide};
  std::vector<Voxel> lit{};
  for (uint16_t index{0u}; index < kVoxels; index++) {
    auto const x{static_cast<uint8_t>(index % kLedsPerSide)};
    auto const y{static_cast<uint8_t>((index / kLedsPerSide) % kLedsPerSide)};
    auto const z{static_cast<uint8_t>(index / (kLedsPerSide * kLedsPerSide))};
    if (frame.GetVoxel(x, y, z) != 0u) {
      lit.push_back(Voxel{x, y, z});
    }
  }
  return lit;
}

// Whether `voxel` is one of the 2 x 2 voxels in the middle of the bottom,
// where a drop is shot up.
inline bool IsInTheMiddleOfTheBottom(Voxel voxel) {
  bool const middle_x{(voxel.x == 3u) || (voxel.x == 4u)};
  bool const middle_y{(voxel.y == 3u) || (voxel.y == 4u)};
  return (voxel.z == 0u) && middle_x && middle_y;
}

// The fewest and the most voxels a frame showed lit at a step.
struct LitCounts {
  uint16_t fewest;
  uint16_t most;
};

// Steps `fountain` `steps` times and returns the fewest and the most voxels it
// showed lit after a step.
inline LitCounts FewestAndMostLitOver(Fountain& fountain, uint16_t steps) {
  LitCounts counts{UINT16_MAX, 0u};
  Frame frame;
  for (uint16_t step{0u}; step < steps; step++) {
    fountain.Step();
    fountain.Draw(frame);
    uint16_t const lit{CountLit(frame)};
    counts.fewest = std::min(counts.fewest, lit);
    counts.most = std::max(counts.most, lit);
  }
  return counts;
}

// Steps `fountain` `steps` times and returns the layers it lit a voxel in
// over them all, layer z as bit z.
inline uint8_t LayersLitOver(Fountain& fountain, uint16_t steps) {
  uint8_t layers{0u};
  Frame frame;
  for (uint16_t step{0u}; step < steps; step++) {
    fountain.Step();
    fountain.Draw(frame);
    layers = utl::Bit<uint8_t>::Combine(layers, LitLayers(frame));
  }
  return layers;
}

// The sides of the middle 2 x 2 of the bottom on which a voxel of the bottom
// was lit: below x 3 or above x 4, below y 3 or above y 4.
struct Sides {
  bool below_x;
  bool above_x;
  bool below_y;
  bool above_y;
};

// The voxels of a row of the bottom below the middle 2 x 2, 0 to 2, and above
// it, 5 to 7, a bit each.
constexpr uint8_t kBelowTheMiddle{0x07u};
constexpr uint8_t kAboveTheMiddle{0xE0u};

inline bool IsAnyLit(uint8_t row, uint8_t voxels) {
  return utl::Bit<uint8_t>::ReadBitGroup(row, voxels) != 0u;
}

// Steps `fountain` `steps` times and returns the sides of the middle of the
// bottom on which it lit a voxel of the bottom over them all.
inline Sides SidesOfTheBottomLitOver(Fountain& fountain, uint16_t steps) {
  Sides sides{false, false, false, false};
  Frame frame;
  for (uint16_t step{0u}; step < steps; step++) {
    fountain.Step();
    fountain.Draw(frame);
    for (uint8_t i{0u}; i < kLedsPerSide; i++) {
      uint8_t const row_x{frame.GetVoxelsX(i, 0u)};
      uint8_t const row_y{frame.GetVoxelsY(i, 0u)};
      sides.below_x = sides.below_x || IsAnyLit(row_x, kBelowTheMiddle);
      sides.above_x = sides.above_x || IsAnyLit(row_x, kAboveTheMiddle);
      sides.below_y = sides.below_y || IsAnyLit(row_y, kBelowTheMiddle);
      sides.above_y = sides.above_y || IsAnyLit(row_y, kAboveTheMiddle);
    }
  }
  return sides;
}

// The rises of `times` drops shot up anew, rise r as bit r.
inline uint32_t RisesShotUp(uint16_t times) {
  uint32_t rises{0u};
  for (uint16_t i{0u}; i < times; i++) {
    rises = utl::Bit<uint32_t>::SetBit(rises, internal::ShotUp().rise);
  }
  return rises;
}

// The spreads of `times` drops shot up anew, spread s as bit s.
inline uint8_t SpreadsShotUp(uint16_t times) {
  uint8_t spreads{0u};
  for (uint16_t i{0u}; i < times; i++) {
    spreads = utl::Bit<uint8_t>::SetBit(spreads, internal::ShotUp().spread);
  }
  return spreads;
}

// A drop shot up at `angle` with the speeds `rise` and `spread`, `age` steps
// ago.
inline internal::FountainDrop DropOf(uint8_t angle, uint8_t rise,
                                     uint8_t spread, uint8_t age) {
  return internal::FountainDrop{angle, rise, spread, age};
}

// Each test seeds the effects with 1.
class FountainTest : public ::testing::Test {
 protected:
  void SetUp() override { SeedEffects(1u); }
};

}  // namespace ledcube

#endif  // LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_EFFECT_FOUNTAINFIXTURE_H_
