// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later
//
// What the tests of test/unit/sim/SimulationTest.cpp share.

#ifndef LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_SIM_SIMULATIONFIXTURE_H_
#define LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_SIM_SIMULATIONFIXTURE_H_

#include <Utl.h>
#include <gtest/gtest.h>
#include <stdint.h>
#include <utl/attributes.h>
#include <utl/status.h>

#include "Arduino.h"
#include "avr/io.h"
#include "ledcube/Frame.h"
#include "sim/Simulation.h"

namespace ledcube::sim {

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
    utl::Discard(
        simulation.cube().Draw([](Frame& frame) { frame.SetVoxel(1, 2, 7); }));
    // Cannot fail: the cube runs.
    utl::Discard(simulation.cube().SetNextFrameReady());
  }

  static void DoNothing(uint32_t /*now*/) {}
};

}  // namespace ledcube::sim

#endif  // LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_SIM_SIMULATIONFIXTURE_H_
