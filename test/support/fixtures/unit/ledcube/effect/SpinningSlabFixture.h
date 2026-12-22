// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later
//
// What the tests of test/unit/ledcube/effect/SpinningSlabTest.cpp share.

#ifndef LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_EFFECT_SPINNINGSLABFIXTURE_H_
#define LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_EFFECT_SPINNINGSLABFIXTURE_H_

#include <stdint.h>
#include <utl/array.h>

#include "ledcube/Frame.h"
#include "ledcube/effect/SpinningSlab.h"

namespace ledcube {

// The rows of a layer, from y = 0, each a byte, bit x for the voxel at x.
using LayerRows = utl::array<uint8_t, kLedsPerSide>;

// The steps of a turn: 4 of the 256ths of a turn each.
constexpr uint8_t kStepsPerTurn{64u};

inline void StepBy(SpinningSlab& slab, uint8_t steps) {
  for (uint8_t i{0u}; i < steps; i++) {
    slab.Step();
  }
}

inline LayerRows ReadLayer(Frame const& frame, uint8_t z) {
  LayerRows rows{};
  for (uint8_t y{0u}; y < kLedsPerSide; y++) {
    rows[y] = frame.GetVoxelsX(y, z);
  }
  return rows;
}

// Whether every layer of `frame` shows what its bottom layer shows.
inline bool IsTheSameInEveryLayer(Frame const& frame) {
  LayerRows const bottom{ReadLayer(frame, 0u)};
  bool same{true};
  for (uint8_t z{1u}; z < kLedsPerSide; z++) {
    same = same && (ReadLayer(frame, z) == bottom);
  }
  return same;
}

// Whether the bottom layer of `frame` lights each voxel the half turn about
// the axis brings onto another lit one.
inline bool IsSymmetricAboutTheAxis(Frame const& frame) {
  bool symmetric{true};
  for (uint8_t x{0u}; x < kLedsPerSide; x++) {
    for (uint8_t y{0u}; y < kLedsPerSide; y++) {
      uint8_t const turned_x{static_cast<uint8_t>(kLastCoordinate - x)};
      uint8_t const turned_y{static_cast<uint8_t>(kLastCoordinate - y)};
      symmetric = symmetric && (frame.GetVoxel(x, y, 0u) ==
                                frame.GetVoxel(turned_x, turned_y, 0u));
    }
  }
  return symmetric;
}

// The voxels the bottom layer of `frame` lights.
inline uint8_t CountLitInALayer(Frame const& frame) {
  uint8_t lit{0u};
  for (uint8_t x{0u}; x < kLedsPerSide; x++) {
    for (uint8_t y{0u}; y < kLedsPerSide; y++) {
      lit = static_cast<uint8_t>(lit + frame.GetVoxel(x, y, 0u));
    }
  }
  return lit;
}

}  // namespace ledcube

#endif  // LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_EFFECT_SPINNINGSLABFIXTURE_H_
