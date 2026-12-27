// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later
//
// What the tests of test/unit/ledcube/effect/MazeTest.cpp share.

#ifndef LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_EFFECT_MAZEFIXTURE_H_
#define LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_EFFECT_MAZEFIXTURE_H_

#include <gtest/gtest.h>
#include <stdint.h>

#include "ledcube/Frame.h"
#include "ledcube/effect/Maze.h"
#include "ledcube/effect/random.h"
#include "ledcube/effect/way.h"
#include "test/support/frames.h"

namespace ledcube {

// Each test seeds the effects with 1, so that it knows their chance.
class MazeTest : public ::testing::Test {
 protected:
  void SetUp() override { SeedEffects(1u); }
};

// The voxel of a number from 0 to 511, along x first, then y, then z.
inline Voxel NumberedVoxel(uint16_t number) {
  return Voxel{static_cast<uint8_t>(number % 8u),
               static_cast<uint8_t>((number / 8u) % 8u),
               static_cast<uint8_t>(number / 64u)};
}

// The voxels lit beside each lit voxel of a frame, added up, and the most of
// one: in a tree of n voxels 2n - 2, on a single way 2 at most.
struct Joints {
  uint16_t sum;
  uint8_t most;
};

inline Joints JointsOf(Frame const& frame) {
  Joints joints{0u, 0u};
  for (uint16_t number{0u}; number < 512u; number++) {
    Voxel const voxel{NumberedVoxel(number)};
    if (frame.GetVoxel(voxel.x, voxel.y, voxel.z) != 0u) {
      uint8_t const beside{internal::LitBeside(frame, voxel)};
      joints.sum = static_cast<uint16_t>(joints.sum + beside);
      joints.most = (beside > joints.most) ? beside : joints.most;
    }
  }
  return joints;
}

// The cells of the maze lit in `frame`.
inline uint8_t CountCells(Frame const& frame) {
  uint8_t cells{0u};
  for (uint16_t number{0u}; number < 512u; number++) {
    Voxel const voxel{NumberedVoxel(number)};
    bool const lit{frame.GetVoxel(voxel.x, voxel.y, voxel.z) != 0u};
    if (lit && internal::IsCell(voxel)) {
      cells++;
    }
  }
  return cells;
}

// Steps `maze` until it shows fewer voxels than before, the gap of the
// searcher, and returns the maze as it was whole.
inline Frame Grown(Maze& maze) {
  Frame whole;
  Frame next;
  while (CountLit(next) >= CountLit(whole)) {
    whole = next;
    maze.Step();
    maze.Draw(next);
  }
  return whole;
}

// The steps `maze` takes until it is done, 1000 at most.
inline uint16_t StepsToTheEnd(Maze& maze) {
  uint16_t steps{0u};
  while (!maze.IsDone() && (steps < 1000u)) {
    maze.Step();
    steps++;
  }
  return steps;
}

}  // namespace ledcube

#endif  // LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_EFFECT_MAZEFIXTURE_H_
