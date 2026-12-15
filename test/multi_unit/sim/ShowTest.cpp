// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "sim/Show.h"

#include <Utl.h>
#include <gtest/gtest.h>
#include <stdint.h>
#include <utl/status.h>

#include <string>

#include "Arduino.h"
#include "avr/io.h"
#include "sim/ShowRunner.h"
#include "sim/render.h"

namespace ledcube::sim {
namespace {

using CubeSimulation = ShowRunner::CubeSimulation;

// Puts the mock's pins and SPI back as they were, after the show played on
// the cube.
class ShowTest : public ::testing::Test {
 protected:
  void TearDown() override {
    mock_pins = MockPins{};
    ResetMockSpi();
  }
};

// Tests the front one refresh after 12.36 s, when the greeting has followed
// the wave and its first letter stands on the front.
TEST_F(ShowTest, PlaysTheGreetingOnTheFrontAfterTheWave) {
  CubeSimulation simulation;
  Show show;
  simulation.cube().Begin();
  ASSERT_EQ(simulation.cube().Start(), utl::Status::Ok());
  // Runs the show for `milliseconds`, as a sketch's loop().
  auto const play{[&simulation, &show](uint32_t milliseconds) {
    simulation.Run(milliseconds, [&simulation, &show](uint32_t now) {
      show.Update(simulation.cube(), now);
    });
  }};
  // The wave's dissolve of 1 s, its 10 s, the wipe of 0.8 s into the
  // greeting, and its first steps.
  play(12360);
  simulation.Look();  // forgets what the refreshes before showed

  play(10);
  std::string const front{RenderFront(simulation.Look())};

  // The H of "Hello, cube", and the e coming in at the right.
  EXPECT_EQ(front,
            "front\n"
            "..#..#..\n"
            "..#..#..\n"
            "..#..#..\n"
            "..####.#\n"
            "..#..#.#\n"
            "..#..#.#\n"
            "..#..#..\n"
            "........\n");
}

}  // namespace
}  // namespace ledcube::sim
