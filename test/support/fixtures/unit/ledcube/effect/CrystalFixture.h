// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later
//
// What the tests of test/unit/ledcube/effect/CrystalTest.cpp share.

#ifndef LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_EFFECT_CRYSTALFIXTURE_H_
#define LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_EFFECT_CRYSTALFIXTURE_H_

#include <gtest/gtest.h>
#include <stdint.h>

#include "ledcube/Frame.h"
#include "ledcube/effect/Crystal.h"
#include "ledcube/effect/random.h"
#include "ledcube/effect/way.h"
#include "test/support/frames.h"

namespace ledcube {

// Each test seeds the effects with 1, so that it knows their chance.
class CrystalTest : public ::testing::Test {
 protected:
  void SetUp() override { SeedEffects(1u); }
};

// A cube of the seed of the parameter: what holds whatever chance has it.
class CrystalSeedTest : public ::testing::TestWithParam<uint32_t> {
 protected:
  void SetUp() override { SeedEffects(GetParam()); }
};

// Steps `effect` until it is done, 2000 steps at most, and returns the steps.
inline uint16_t StepUntilDone(Crystal& effect) {
  uint16_t steps{0u};
  while (!effect.IsDone() && (steps < 2000u)) {
    effect.Step();
    steps++;
  }
  return steps;
}

// The voxels of 1000 drawn on the faces that lie on none.
inline uint16_t CountOffTheFacesOf1000() {
  uint16_t off{0u};
  for (uint16_t i{0u}; i < 1000u; i++) {
    Voxel const voxel{internal::VoxelOnAFace()};
    bool const on_a_face{((voxel.x % 7u) == 0u) || ((voxel.y % 7u) == 0u) ||
                         ((voxel.z % 7u) == 0u)};
    off = static_cast<uint16_t>(off + (on_a_face ? 0u : 1u));
  }
  return off;
}

// The voxels of the piece of `frame` that the lit voxel `start` is a part of:
// itself and each lit voxel reached from one of them.
inline uint16_t CountInPieceOf(Frame const& frame, Voxel start) {
  Frame piece;
  piece.SetVoxel(start.x, start.y, start.z);
  uint16_t before{0u};
  while (CountLit(piece) != before) {
    before = CountLit(piece);
    for (uint16_t i{0u}; i < 512u; i++) {
      Voxel const voxel{static_cast<uint8_t>(i % 8u),
                        static_cast<uint8_t>((i / 8u) % 8u),
                        static_cast<uint8_t>(i / 64u)};
      if ((frame.GetVoxel(voxel.x, voxel.y, voxel.z) != 0u) &&
          (internal::LitBeside(piece, voxel) != 0u)) {
        piece.SetVoxel(voxel.x, voxel.y, voxel.z);
      }
    }
  }
  return before;
}

}  // namespace ledcube

#endif  // LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_EFFECT_CRYSTALFIXTURE_H_
