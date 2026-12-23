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

/*!
 * Test that a run of 3 ms from the start calls the loop with each
 * millisecond from 0.
 */
TEST_F(SimulationTest, CallsTheLoopOnceAMillisecondWithTheTime) {
  CubeSimulation simulation;
  std::vector<uint32_t> times;

  simulation.Run(3, [&times](uint32_t now) { times.push_back(now); });

  EXPECT_EQ(times, (std::vector<uint32_t>{0, 1, 2}));
}

/*!
 * Test that a run of 0 ms on a started cube calls neither the loop nor
 * Update().
 */
TEST_F(SimulationTest, RunsNothingForNoTime) {
  CubeSimulation simulation;
  StartCube(simulation);
  std::vector<uint32_t> times;

  simulation.Run(0, [&times](uint32_t now) { times.push_back(now); });

  EXPECT_EQ(times, (std::vector<uint32_t>{}));
  EXPECT_EQ(simulation.cube().current_layer(), 0);
}

/*!
 * Test that a second run of 2 ms after a first gives the loop times that
 * follow on from 2 rather than start at 0 again.
 */
TEST_F(SimulationTest, GoesOnFromTheTimeTheRunBeforeEnded) {
  CubeSimulation simulation;
  simulation.Run(2, DoNothing);
  std::vector<uint32_t> times;

  simulation.Run(2, [&times](uint32_t now) { times.push_back(now); });

  EXPECT_EQ(times, (std::vector<uint32_t>{2, 3}));
}

/*!
 * Test that the times of two runs of 3 and 4 ms add up.
 */
TEST_F(SimulationTest, GivesTheTimeItRan) {
  CubeSimulation simulation;

  simulation.Run(3, DoNothing);
  simulation.Run(4, DoNothing);

  EXPECT_EQ(simulation.now(), 7u);
}

/*!
 * Test that 5 ms and 10 ms make 4 and 8 calls of Update(), one each
 * 1.25 ms, as Timer1 calls it on the board.
 */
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

/*!
 * Test that an advance of 25 ms, two refreshes of 10 ms and half of a third,
 * runs the two whole refreshes, the half of the third waiting.
 */
TEST_F(SimulationTest, AdvancesByTheWholeRefreshesOfTheTimeGiven) {
  CubeSimulation simulation;

  simulation.Advance(25, DoNothing);

  EXPECT_EQ(simulation.now(), 20u);
}

/*!
 * Test that 5 ms after 25 ms complete the third refresh.
 */
TEST_F(SimulationTest, RunsTheRestOfARefreshAtTheNextAdvance) {
  CubeSimulation simulation;
  simulation.Advance(25, DoNothing);

  simulation.Advance(5, DoNothing);

  EXPECT_EQ(simulation.now(), 30u);
}

/*!
 * Test that 5 s at once, as a browser in the background for long passes
 * them, are cut to the second that an advance runs at most.
 */
TEST_F(SimulationTest, RunsASecondAtMostAtOnce) {
  CubeSimulation simulation;

  simulation.Advance(5000, DoNothing);

  EXPECT_EQ(simulation.now(), 1000u);
}

/*!
 * Test that of 1005 ms and then 5 ms, the 5 ms beyond the second are
 * dropped, so that the second advance has no whole refresh to run.
 */
TEST_F(SimulationTest, DropsWhatIsBeyondASecondInsteadOfKeepingIt) {
  CubeSimulation simulation;
  simulation.Advance(1005, DoNothing);

  simulation.Advance(5, DoNothing);

  EXPECT_EQ(simulation.now(), 1000u);
}

/*!
 * Test that the largest time after a rest of 5 ms, which must not overflow
 * when the rest is added, runs one second.
 */
TEST_F(SimulationTest, RunsASecondOfTheLargestTimeWithTheRestBefore) {
  CubeSimulation simulation;
  simulation.Advance(5, DoNothing);

  simulation.Advance(UINT32_MAX, DoNothing);

  EXPECT_EQ(simulation.now(), 1000u);
}

/*!
 * Test that a refresh, 8 layers at 800 a second, is 10 ms long, where the
 * compiler computes it and at run time.
 */
TEST_F(SimulationTest, RefreshesEveryLayerIn10Milliseconds) {
  static_assert(CubeSimulation::kMillisecondsPerRefresh == 10u);

  EXPECT_EQ(CubeSimulation::kMillisecondsPerRefresh, 10u);
}

/*!
 * Test that a voxel of the top layer that the loop draws for 20 ms, two
 * refreshes, is shown by the look then.
 */
TEST_F(SimulationTest, ShowsWhatTheLoopDraws) {
  CubeSimulation simulation;
  StartCube(simulation);

  simulation.Run(20,
                 [&simulation](uint32_t /*now*/) { DrawAVoxel(simulation); });

  EXPECT_EQ(simulation.Look().GetVoxel(1, 2, 7), 1);
}

/*!
 * Test that a look after Stop() sees the cube dark.
 *
 * - The loop draws a voxel for 20 ms, and a look sees it.
 * - The cube stops and runs on for 20 ms.
 * - The next look sees the voxel dark.
 */
TEST_F(SimulationTest, ShowsADarkCubeOnceStopped) {
  CubeSimulation simulation;
  StartCube(simulation);
  simulation.Run(20,
                 [&simulation](uint32_t /*now*/) { DrawAVoxel(simulation); });
  ASSERT_EQ(simulation.Look().GetVoxel(1, 2, 7), 1);

  ASSERT_EQ(simulation.cube().Stop(), utl::Status::Ok());
  simulation.Run(20, DoNothing);

  EXPECT_EQ(simulation.Look().GetVoxel(1, 2, 7), 0);
}

}  // namespace
}  // namespace ledcube::sim
