// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later
//
// What the tests of test/unit/ledcube/effect/WanderingLineTest.cpp share.

#ifndef LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_EFFECT_WANDERINGLINEFIXTURE_H_
#define LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_EFFECT_WANDERINGLINEFIXTURE_H_

#include <stdint.h>

#include <algorithm>

#include "ledcube/Frame.h"
#include "ledcube/effect/WanderingLine.h"
#include "ledcube/text/glyph.h"
#include "ledcube/text/ring.h"

namespace ledcube {

// The voxels `frame` lights in the 36 columns that are on no side face.
inline uint16_t CountLitWithin(Frame const& frame) {
  uint16_t lit{0u};
  for (uint8_t z{0u}; z < kLedsPerSide; z++) {
    for (uint8_t y{1u}; y < kLastCoordinate; y++) {
      for (uint8_t x{1u}; x < kLastCoordinate; x++) {
        lit = static_cast<uint16_t>(lit + frame.GetVoxel(x, y, z));
      }
    }
  }
  return lit;
}

// Where the head of a line came to, and the most layers it moved in a step.
struct HeadRange {
  uint8_t lowest;
  uint8_t highest;
  uint8_t greatest_move;
};

// The layer of the voxel in the column of the ring at `index`.
inline uint8_t HeightAt(Frame const& frame, uint8_t index) {
  internal::ColumnAt const at{internal::ColumnOnRing(index)};
  uint8_t height{0u};
  for (uint8_t z{0u}; z < kLedsPerSide; z++) {
    if (frame.GetVoxel(at.x, at.y, z) != 0u) {
      height = z;
    }
  }
  return height;
}

// Steps `line`, new, `steps` times and follows its head round the ring.
inline HeadRange RangeOfTheHead(WanderingLine& line, uint16_t steps) {
  HeadRange range{kLastCoordinate, 0u, 0u};
  uint8_t last{3u};
  for (uint16_t i{1u}; i <= steps; i++) {
    line.Step();
    Frame frame;
    line.Draw(frame);
    uint8_t const height{
        HeightAt(frame, static_cast<uint8_t>(i % internal::kRingLength))};
    uint8_t const move{static_cast<uint8_t>((height > last) ? (height - last)
                                                            : (last - height))};
    range.lowest = std::min(range.lowest, height);
    range.highest = std::max(range.highest, height);
    range.greatest_move = std::max(range.greatest_move, move);
    last = height;
  }
  return range;
}

}  // namespace ledcube

#endif  // LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_EFFECT_WANDERINGLINEFIXTURE_H_
