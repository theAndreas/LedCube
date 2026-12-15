// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "sim/Simulation.h"

#include <Utl.h>
#include <gtest/gtest.h>
#include <stdint.h>
#include <utl/status.h>

#include <vector>

#include "ledcube/Frame.h"
#include "test/support/fixtures/unit/sim/SimulationFixture.h"

namespace ledcube::sim {
namespace {

// Tests a run of 3 ms from the start, whose loop sees each millisecond from
// 0.
TEST_F(SimulationTest, CallsTheLoopOnceAMillisecondWithTheTime) {
  CubeSimulation simulation;
  std::vector<uint32_t> times;

  simulation.Run(3, [&times](uint32_t now) { times.push_back(now); });

  EXPECT_EQ(times, (std::vector<uint32_t>{0, 1, 2}));
}

// Tests a run of 0 ms on a started cube: neither the loop nor an Update().
TEST_F(SimulationTest, RunsNothingForNoTime) {
  CubeSimulation simulation;
  StartCube(simulation);
  std::vector<uint32_t> times;

  simulation.Run(0, [&times](uint32_t now) { times.push_back(now); });

  EXPECT_EQ(times, (std::vector<uint32_t>{}));
  EXPECT_EQ(simulation.cube().current_layer(), 0);
}

// Tests a second run of 2 ms after a first, whose times follow on from 2
// rather than start at 0 again.
TEST_F(SimulationTest, GoesOnFromTheTimeTheRunBeforeEnded) {
  CubeSimulation simulation;
  simulation.Run(2, DoNothing);
  std::vector<uint32_t> times;

  simulation.Run(2, [&times](uint32_t now) { times.push_back(now); });

  EXPECT_EQ(times, (std::vector<uint32_t>{2, 3}));
}

// Tests two runs of 3 and 4 ms, whose times add up.
TEST_F(SimulationTest, GivesTheTimeItRan) {
  CubeSimulation simulation;

  simulation.Run(3, DoNothing);
  simulation.Run(4, DoNothing);

  EXPECT_EQ(simulation.now(), 7u);
}

// Tests 5 ms and 10 ms: 4 and 8 calls of Update(), one each 1.25 ms, as
// Timer1 calls it on the board.
TEST_F(SimulationTest, UpdatesTheCube800TimesASecond) {
  CubeSimulation simulation;
  StartCube(simulation);

  simulation.Run(5, DoNothing);
  uint8_t const after_5_ms{simulation.cube().current_layer()};
  simulation.Run(5, DoNothing);
  uint8_t const after_10_ms{simulation.cube().current_layer()};

  EXPECT_EQ(after_5_ms, 4);
  EXPECT_EQ(after_10_ms, 8);
}

// Tests the length of a refresh, 8 layers at 800 a second, where the compiler
// computes it and at run time.
TEST_F(SimulationTest, RefreshesEveryLayerIn10Milliseconds) {
  static_assert(CubeSimulation::kMillisecondsPerRefresh == 10u);

  EXPECT_EQ(CubeSimulation::kMillisecondsPerRefresh, 10u);
}

// Tests a voxel of the top layer that the loop draws for 20 ms, two
// refreshes, which the look then shows.
TEST_F(SimulationTest, ShowsWhatTheLoopDraws) {
  CubeSimulation simulation;
  StartCube(simulation);

  simulation.Run(20,
                 [&simulation](uint32_t /*now*/) { DrawAVoxel(simulation); });

  EXPECT_EQ(simulation.Look().GetVoxelFast(1, 2, 7), 1);
}

/*
 * Tests the look after Stop():
 * - the loop draws a voxel for 20 ms, and a look sees it;
 * - the cube stops and runs on for 20 ms;
 * - the next look sees the voxel dark.
 */
TEST_F(SimulationTest, ShowsADarkCubeOnceStopped) {
  CubeSimulation simulation;
  StartCube(simulation);
  simulation.Run(20,
                 [&simulation](uint32_t /*now*/) { DrawAVoxel(simulation); });
  ASSERT_EQ(simulation.Look().GetVoxelFast(1, 2, 7), 1);

  ASSERT_EQ(simulation.cube().Stop(), utl::Status::Ok());
  simulation.Run(20, DoNothing);

  EXPECT_EQ(simulation.Look().GetVoxelFast(1, 2, 7), 0);
}

}  // namespace
}  // namespace ledcube::sim
