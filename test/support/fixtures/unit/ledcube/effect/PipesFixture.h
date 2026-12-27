// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later
//
// What the tests of test/unit/ledcube/effect/PipesTest.cpp share.

#ifndef LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_EFFECT_PIPESFIXTURE_H_
#define LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_EFFECT_PIPESFIXTURE_H_

#include <gtest/gtest.h>
#include <stdint.h>

#include "ledcube/Frame.h"
#include "ledcube/effect/Pipes.h"
#include "ledcube/effect/random.h"
#include "ledcube/effect/way.h"

namespace ledcube {

// Each test seeds the effects with 1, so that it knows their chance.
class PipesTest : public ::testing::Test {
 protected:
  void SetUp() override { SeedEffects(1u); }
};

// A cube of the seed of the parameter: what holds whatever chance has it.
class PipesSeedTest : public ::testing::TestWithParam<uint32_t> {
 protected:
  void SetUp() override { SeedEffects(GetParam()); }
};

// A pipe along x in the middle of the cube, from x 2 to its head at x 4.
inline Frame PipeAlongX() {
  Frame pipe;
  pipe.SetVoxelsX(3u, 3u, 0x1Cu);
  return pipe;
}

// How often, of 1000 draws, the pipe of PipeAlongX() goes on, up along x, and
// how often back.
struct Bends {
  uint16_t straight;
  uint16_t back;
};

inline Bends BendsOf1000() {
  Frame const pipe{PipeAlongX()};
  Bends bends{};
  for (uint16_t i{0u}; i < 1000u; i++) {
    uint8_t const way{internal::WayOn(0u, pipe, Voxel{4u, 3u, 3u})};
    bends.straight =
        static_cast<uint16_t>(bends.straight + ((way == 0u) ? 1u : 0u));
    bends.back = static_cast<uint16_t>(bends.back + ((way == 1u) ? 1u : 0u));
  }
  return bends;
}

// Steps `effect` until it is done, 2000 steps at most, and returns the steps.
inline uint16_t StepUntilDone(Pipes& effect) {
  uint16_t steps{0u};
  while (!effect.IsDone() && (steps < 2000u)) {
    effect.Step();
    steps++;
  }
  return steps;
}

// The dark voxels of `frame` with none lit beside them: room for a pipe.
inline uint16_t CountRoom(Frame const& frame) {
  uint16_t room{0u};
  for (uint8_t z{0u}; z < kLedsPerSide; z++) {
    for (uint8_t y{0u}; y < kLedsPerSide; y++) {
      for (uint8_t x{0u}; x < kLedsPerSide; x++) {
        bool const is_room{(frame.GetVoxel(x, y, z) == 0u) &&
                           (internal::LitBeside(frame, Voxel{x, y, z}) == 0u)};
        room = static_cast<uint16_t>(room + (is_room ? 1u : 0u));
      }
    }
  }
  return room;
}

// The lit voxels of `frame` with more than two lit beside them, where a pipe
// would touch another or itself.
inline uint16_t CountTouching(Frame const& frame) {
  uint16_t touching{0u};
  for (uint8_t z{0u}; z < kLedsPerSide; z++) {
    for (uint8_t y{0u}; y < kLedsPerSide; y++) {
      for (uint8_t x{0u}; x < kLedsPerSide; x++) {
        bool const touches{(frame.GetVoxel(x, y, z) != 0u) &&
                           (internal::LitBeside(frame, Voxel{x, y, z}) > 2u)};
        touching = static_cast<uint16_t>(touching + (touches ? 1u : 0u));
      }
    }
  }
  return touching;
}

}  // namespace ledcube

#endif  // LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_EFFECT_PIPESFIXTURE_H_
