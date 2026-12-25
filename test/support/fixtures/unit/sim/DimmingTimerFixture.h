// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later
//
// What the tests of test/unit/sim/DimmingTimerTest.cpp share: a simulated
// cube that dims through DimmingTimer.

#ifndef LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_SIM_DIMMINGTIMERFIXTURE_H_
#define LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_SIM_DIMMINGTIMERFIXTURE_H_

#include <Utl.h>
#include <gtest/gtest.h>
#include <utl/attributes.h>
#include <utl/status.h>

#include "Arduino.h"
#include "avr/io.h"
#include "ledcube/Frame.h"
#include "sim/DimmingTimer.h"
#include "sim/Simulation.h"

namespace ledcube::sim {

using DimmingSimulation = Simulation<11, 13, 10, DimmingTimer>;

class DimmingTimerTest : public ::testing::Test {
 protected:
  void TearDown() override {
    DimmingTimer::SetBrightness(DimmingTimer::kMaxBrightness);
    mock_pins = MockPins{};
    ResetMockSpi();
  }

  // Starts the cube of `simulation`, as a sketch's setup() does.
  static void StartCube(DimmingSimulation& simulation) {
    simulation.cube().Begin();
    EXPECT_EQ(simulation.cube().Start(), utl::Status::Ok());
  }

  // Draws the voxel (1, 2, 7) for two refreshes, so that a look sees it.
  static void DrawAVoxel(DimmingSimulation& simulation) {
    simulation.Run(20, [&simulation](uint32_t /*now*/) {
      // Refused while the frame drawn before waits; it is the same frame.
      utl::Discard(simulation.cube().Draw(
          [](Frame& frame) { frame.SetVoxel(1, 2, 7); }));
      // Cannot fail: the cube runs.
      utl::Discard(simulation.cube().SetNextFrameReady());
    });
  }
};

}  // namespace ledcube::sim

#endif  // LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_SIM_DIMMINGTIMERFIXTURE_H_
