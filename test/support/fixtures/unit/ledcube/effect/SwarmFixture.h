// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later
//
// What the tests of test/unit/ledcube/effect/SwarmTest.cpp share.

#ifndef LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_EFFECT_SWARMFIXTURE_H_
#define LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_EFFECT_SWARMFIXTURE_H_

#include <Utl.h>
#include <gtest/gtest.h>
#include <stdint.h>
#include <utl/bit.h>

#include <algorithm>

#include "ledcube/Frame.h"
#include "ledcube/effect/Swarm.h"
#include "ledcube/effect/random.h"
#include "ledcube/math/Xorshift32.h"
#include "test/support/frames.h"

namespace ledcube {

// Ten boids, each as `boid`.
inline internal::Boids BoidsAllAt(internal::Boid boid) {
  internal::Boids boids{};
  boids.fill(boid);
  return boids;
}

// The number a copy of `generator` draws next, leaving `generator` as it is.
inline uint32_t NextOf(Xorshift32 generator) { return generator(); }

inline void StepBy(Swarm& swarm, uint16_t steps) {
  for (uint16_t i{0u}; i < steps; i++) {
    swarm.Step();
  }
}

// The coordinates along each axis at which voxels are lit, coordinate c as bit
// c.
struct LitCoordinates {
  uint8_t x;
  uint8_t y;
  uint8_t z;
};

inline LitCoordinates LitCoordinatesOf(Frame const& frame) {
  LitCoordinates lit{0u, 0u, 0u};
  for (uint8_t z{0u}; z < kLedsPerSide; z++) {
    for (uint8_t y{0u}; y < kLedsPerSide; y++) {
      uint8_t const row{frame.GetVoxelsX(y, z)};
      if (row != 0u) {
        lit.x = utl::Bit<uint8_t>::Combine(lit.x, row);
        lit.y = utl::Bit<uint8_t>::SetBit(lit.y, y);
        lit.z = utl::Bit<uint8_t>::SetBit(lit.z, z);
      }
    }
  }
  return lit;
}

inline LitCoordinates Combined(LitCoordinates a, LitCoordinates b) {
  return LitCoordinates{utl::Bit<uint8_t>::Combine(a.x, b.x),
                        utl::Bit<uint8_t>::Combine(a.y, b.y),
                        utl::Bit<uint8_t>::Combine(a.z, b.z)};
}

// The highest coordinate in `coordinates`, coordinate c as bit c, less the
// lowest; 0 where it holds none.
inline uint8_t SpanOf(uint8_t coordinates) {
  uint8_t lowest{kLedsPerSide};
  uint8_t highest{0u};
  for (uint8_t c{0u}; c < kLedsPerSide; c++) {
    if (utl::Bit<uint8_t>::ReadBit(coordinates, c)) {
      lowest = std::min(lowest, c);
      highest = c;
    }
  }
  return (lowest > highest) ? uint8_t{0u}
                            : static_cast<uint8_t>(highest - lowest);
}

// The widest span of the voxels `frame` lights along an axis.
inline uint8_t WidestSpanOf(Frame const& frame) {
  LitCoordinates const lit{LitCoordinatesOf(frame)};
  return std::max({SpanOf(lit.x), SpanOf(lit.y), SpanOf(lit.z)});
}

/*
 * What a swarm showed over steps: the most voxels lit at a step, the widest
 * span along an axis at a step, and the coordinates lit along each axis over
 * all of them.
 */
struct SwarmShown {
  uint16_t most_lit;
  uint8_t widest_span;
  LitCoordinates reached;
};

inline SwarmShown SwarmShownOver(Swarm& swarm, uint16_t steps) {
  SwarmShown shown{0u, 0u, {0u, 0u, 0u}};
  Frame frame;
  for (uint16_t step{0u}; step < steps; step++) {
    swarm.Step();
    swarm.Draw(frame);
    shown.most_lit = std::max(shown.most_lit, CountLit(frame));
    shown.widest_span = std::max(shown.widest_span, WidestSpanOf(frame));
    shown.reached = Combined(shown.reached, LitCoordinatesOf(frame));
  }
  return shown;
}

// What boids of chance took: the voxels along each axis, voxel v as bit v,
// and whether every one was at rest.
struct BoidsOfChance {
  LitCoordinates voxels;
  bool at_rest;
};

inline BoidsOfChance DrawingBoids(uint16_t times) {
  BoidsOfChance drawn{{0u, 0u, 0u}, true};
  for (uint16_t i{0u}; i < times; i++) {
    internal::Boid const boid{internal::BoidOfChance()};
    Frame frame;
    internal::DrawBoid(boid, frame);
    drawn.voxels = Combined(drawn.voxels, LitCoordinatesOf(frame));
    bool const at_rest{(boid.speed[0] == 0) && (boid.speed[1] == 0) &&
                       (boid.speed[2] == 0)};
    drawn.at_rest = drawn.at_rest && at_rest;
  }
  return drawn;
}

// What goals of chance took: the voxels along each axis, voxel v as bit v,
// and whether every one was in the middle of its voxel.
struct GoalsOfChance {
  LitCoordinates voxels;
  bool in_the_middle;
};

inline GoalsOfChance DrawingGoals(uint16_t times) {
  constexpr uint8_t kPartsPerVoxel{32u};
  constexpr uint8_t kMiddle{16u};
  GoalsOfChance drawn{{0u, 0u, 0u}, true};
  for (uint16_t i{0u}; i < times; i++) {
    internal::SwarmPoint const goal{internal::GoalOfChance()};
    LitCoordinates const voxels{
        utl::Bit<uint8_t>::SetBit(0u, goal[0] / kPartsPerVoxel),
        utl::Bit<uint8_t>::SetBit(0u, goal[1] / kPartsPerVoxel),
        utl::Bit<uint8_t>::SetBit(0u, goal[2] / kPartsPerVoxel)};
    drawn.voxels = Combined(drawn.voxels, voxels);
    bool const in_the_middle{((goal[0] % kPartsPerVoxel) == kMiddle) &&
                             ((goal[1] % kPartsPerVoxel) == kMiddle) &&
                             ((goal[2] % kPartsPerVoxel) == kMiddle)};
    drawn.in_the_middle = drawn.in_the_middle && in_the_middle;
  }
  return drawn;
}

// Each test seeds the effects with 1.
class SwarmTest : public ::testing::Test {
 protected:
  void SetUp() override { SeedEffects(1u); }
};

}  // namespace ledcube

#endif  // LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_EFFECT_SWARMFIXTURE_H_
