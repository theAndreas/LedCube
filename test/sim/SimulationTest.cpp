// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "sim/Simulation.h"

#include <Utl.h>
#include <gtest/gtest.h>
#include <stdint.h>
#include <utl/status.h>

#include <vector>

#include "Arduino.h"
#include "avr/io.h"
#include "ledcube/Frame.h"
#include "ledcube/attributes.h"

namespace ledcube::sim {
namespace {

using CubeSimulation = Simulation<11, 13, 10>;

class SimulationTest : public ::testing::Test {
 protected:
  void TearDown() override {
    mock_pins = MockPins{};
    ResetMockSpi();
  }

  // Starts the cube of `simulation`, as a sketch's setup() does.
  static void StartCube(CubeSimulation& simulation) {
    simulation.cube().Begin();
    EXPECT_EQ(simulation.cube().Start(), utl::Status::Ok());
  }

  // Draws the voxel (1, 2, 7) and marks the frame ready, as a sketch's loop()
  // does: on the top layer, which a refresh shows last.
  static void DrawAVoxel(CubeSimulation& simulation) {
    // Refused while the frame drawn before waits; it is the same frame.
    Discard(simulation.cube().Draw(
        [](Frame& frame) { frame.SetVoxelFast(1, 2, 7); }));
    // Cannot fail: the cube runs.
    Discard(simulation.cube().SetNextFrameReady());
  }

  static void DoNothing(uint32_t /*now*/) {}
};

TEST_F(SimulationTest, CallsTheLoopOnceAMillisecondWithTheTime) {
  CubeSimulation simulation;
  std::vector<uint32_t> times;

  simulation.Run(3, [&times](uint32_t now) { times.push_back(now); });

  EXPECT_EQ(times, (std::vector<uint32_t>{0, 1, 2}));
}

TEST_F(SimulationTest, RunsNothingForNoTime) {
  CubeSimulation simulation;
  StartCube(simulation);
  std::vector<uint32_t> times;

  simulation.Run(0, [&times](uint32_t now) { times.push_back(now); });

  EXPECT_EQ(times, (std::vector<uint32_t>{}));
  EXPECT_EQ(simulation.cube().current_layer(), 0);
}

TEST_F(SimulationTest, GoesOnFromTheTimeTheRunBeforeEnded) {
  CubeSimulation simulation;
  simulation.Run(2, DoNothing);
  std::vector<uint32_t> times;

  simulation.Run(2, [&times](uint32_t now) { times.push_back(now); });

  EXPECT_EQ(times, (std::vector<uint32_t>{2, 3}));
}

TEST_F(SimulationTest, GivesTheTimeItRan) {
  CubeSimulation simulation;

  simulation.Run(3, DoNothing);
  simulation.Run(4, DoNothing);

  EXPECT_EQ(simulation.now(), 7u);
}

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

TEST_F(SimulationTest, RefreshesEveryLayerIn10Milliseconds) {
  static_assert(CubeSimulation::kMillisecondsPerRefresh == 10u);

  EXPECT_EQ(CubeSimulation::kMillisecondsPerRefresh, 10u);
}

TEST_F(SimulationTest, ShowsWhatTheLoopDraws) {
  CubeSimulation simulation;
  StartCube(simulation);

  simulation.Run(20,
                 [&simulation](uint32_t /*now*/) { DrawAVoxel(simulation); });

  EXPECT_EQ(simulation.Look().GetVoxelFast(1, 2, 7), 1);
}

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
