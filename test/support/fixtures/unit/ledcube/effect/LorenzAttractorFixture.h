// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later
//
// What the tests of test/unit/ledcube/effect/LorenzAttractorTest.cpp share.

#ifndef LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_EFFECT_LORENZATTRACTORFIXTURE_H_
#define LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_EFFECT_LORENZATTRACTORFIXTURE_H_

#include <stdint.h>

#include "ledcube/Frame.h"
#include "ledcube/effect/LorenzAttractor.h"

namespace ledcube {

// The voxels of the last `points` of the first `steps` states.
inline Frame PointsOfTheLast(uint16_t points, uint16_t steps) {
  Frame frame;
  internal::LorenzState state{internal::kLorenzStart};
  for (uint16_t step{1u}; step <= steps; step++) {
    state = internal::Flowed(state);
    if ((step + points) > steps) {
      Voxel const voxel{internal::ToVoxel(state)};
      frame.SetVoxel(voxel.x, voxel.y, voxel.z);
    }
  }
  return frame;
}

// The most steps the point stayed at one side of x, and how far it came.
struct LorenzRun {
  uint32_t longest_in_a_wing;
  int32_t farthest_aside;
  int32_t highest;
  int32_t lowest;
};

inline LorenzRun RunOf(uint32_t steps) {
  internal::LorenzState state{internal::kLorenzStart};
  LorenzRun run{0u, 0, state.z, state.z};
  uint32_t in_the_wing{0u};
  bool was_right{true};
  auto const farther{[](int32_t most, int32_t value) {
    int32_t const size{(value < 0) ? -value : value};
    return (size > most) ? size : most;
  }};
  for (uint32_t i{0u}; i < steps; i++) {
    state = internal::Flowed(state);
    bool const is_right{state.x > 0};
    in_the_wing = (is_right == was_right) ? (in_the_wing + 1u) : 0u;
    was_right = is_right;
    run.longest_in_a_wing = (in_the_wing > run.longest_in_a_wing)
                                ? in_the_wing
                                : run.longest_in_a_wing;
    run.farthest_aside = farther(farther(run.farthest_aside, state.x), state.y);
    run.highest = (state.z > run.highest) ? state.z : run.highest;
    run.lowest = (state.z < run.lowest) ? state.z : run.lowest;
  }
  return run;
}

}  // namespace ledcube

#endif  // LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_EFFECT_LORENZATTRACTORFIXTURE_H_
