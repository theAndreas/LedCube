// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/effect/SineWave.h"

#include <Utl.h>
#include <gtest/gtest.h>
#include <stdint.h>
#include <utl/status.h>

#include <ostream>
#include <string>

#include "Arduino.h"
#include "avr/io.h"
#include "ledcube/Frame.h"
#include "ledcube/LedCube.h"
#include "ledcube/animation/Player.h"

namespace ledcube {
namespace {

// Steps `wave` as a Player does in `milliseconds`, a step each 4 ms.
void StepFor(SineWave& wave, uint32_t milliseconds) {
  uint32_t const steps{milliseconds / SineWave::GetMillisecondsPerStep()};
  for (uint32_t step{0u}; step < steps; step++) {
    wave.Step();
  }
}

// A column (x, y) reads as a byte, bit z for the voxel at z: each holds one
// voxel, at the height of the wave there.

TEST(SineWaveTest, LightsOneVoxelInEachColumnAtTheStart) {
  SineWave wave;
  Frame frame;
  StepFor(wave, 0u);

  wave.Draw(frame);

  EXPECT_EQ(frame.GetVoxelsZFast(3, 3), 0x01u);
  EXPECT_EQ(frame.GetVoxelsZFast(2, 3), 0x02u);
  EXPECT_EQ(frame.GetVoxelsZFast(0, 3), 0x40u);
  EXPECT_EQ(frame.GetVoxelsZFast(5, 1), 0x80u);
  EXPECT_EQ(frame.GetVoxelsZFast(7, 7), 0x01u);
}

TEST(SineWaveTest, DarkensWhatTheFrameHeldBefore) {
  SineWave wave;
  Frame frame;
  frame.SetVoxels();
  StepFor(wave, 0u);

  wave.Draw(frame);

  EXPECT_EQ(frame.GetVoxelsZFast(3, 3), 0x01u);
  EXPECT_EQ(frame.GetVoxelsZFast(0, 3), 0x40u);
}

TEST(SineWaveTest, RaisesTheWaveWithTheTime) {
  SineWave wave;
  Frame frame;
  StepFor(wave, 400u);

  wave.Draw(frame);

  EXPECT_EQ(frame.GetVoxelsZFast(3, 3), 0x80u);
  EXPECT_EQ(frame.GetVoxelsZFast(2, 3), 0x08u);
  EXPECT_EQ(frame.GetVoxelsZFast(5, 1), 0x01u);
}

// The column (2, 3) lies 56 steps of 4 ms farther out than (3, 3), so it
// reaches the height (3, 3) had 224 ms later.
TEST(SineWaveTest, MovesTheWaveOutward) {
  SineWave wave;
  Frame frame;
  StepFor(wave, 400u + 224u);

  wave.Draw(frame);

  EXPECT_EQ(frame.GetVoxelsZFast(2, 3), 0x80u);
}

TEST(SineWaveTest, RepeatsTheWaveEach1024Milliseconds) {
  SineWave wave;
  Frame frame;
  StepFor(wave, 1024u + 400u);

  wave.Draw(frame);

  EXPECT_EQ(frame.GetVoxelsZFast(3, 3), 0x80u);
  EXPECT_EQ(frame.GetVoxelsZFast(2, 3), 0x08u);
}

TEST(SineWaveTest, StepsEachFourMilliseconds) {
  static_assert(SineWave::GetMillisecondsPerStep() == 4u, "4 ms");
  EXPECT_EQ(SineWave::GetMillisecondsPerStep(), 4u);
}

// A wave runs on and on: its end is the Playlist's seconds.
TEST(SineWaveTest, IsNeverDone) {
  static_assert(!SineWave::IsDone(), "a wave runs on");
  EXPECT_FALSE(SineWave::IsDone());
}

// A sketch plays it in a Player on a cube: the Player refuses, when
// compiling, a type that breaks the contract of Animation.h.
class SineWaveOnTheCubeTest : public ::testing::Test {
 protected:
  void TearDown() override {
    mock_pins = MockPins{};
    ResetMockSpi();
  }
};

TEST_F(SineWaveOnTheCubeTest, PlaysInAPlayer) {
  LedCube<11, 13, 10> cube;
  cube.Begin();
  ASSERT_EQ(cube.Start(), utl::Status::Ok());
  Player<SineWave> player;
  player.Start<SineWave>();

  EXPECT_EQ(player.Update(cube, 400u), utl::Status::Ok());

  EXPECT_TRUE(cube.next_frame_ready());
}

/*
 * Each column of a quarter, and so each entry of the table of distances: the
 * column rises from layer 3 to layer 4 where the wave's angle there turns
 * from 0 to 1, at the step of the phase that equals its distance and the step
 * after, 4 ms later. A distance one step off moves both.
 */
struct StepCase {
  char const* name;
  uint8_t x;
  uint8_t y;
  uint32_t last_below;
  uint32_t first_above;
};

void PrintTo(StepCase const& sample, std::ostream* out) { *out << sample.name; }

std::string NameOf(::testing::TestParamInfo<StepCase> const& info) {
  return info.param.name;
}

class SineWaveStepTest : public ::testing::TestWithParam<StepCase> {};

TEST_P(SineWaveStepTest, HoldsTheColumnBelowTheMiddleUpToItsDistance) {
  StepCase const& sample{GetParam()};
  SineWave wave;
  Frame frame;
  StepFor(wave, sample.last_below);

  wave.Draw(frame);

  EXPECT_EQ(frame.GetVoxelsZFast(sample.x, sample.y), 0x08u);
}

TEST_P(SineWaveStepTest, RaisesTheColumnAboveTheMiddleAStepLater) {
  StepCase const& sample{GetParam()};
  SineWave wave;
  Frame frame;
  StepFor(wave, sample.first_above);

  wave.Draw(frame);

  EXPECT_EQ(frame.GetVoxelsZFast(sample.x, sample.y), 0x10u);
}

INSTANTIATE_TEST_SUITE_P(
    Columns, SineWaveStepTest,
    ::testing::Values(
        StepCase{"X4Y4", 4, 4, 180u, 184u}, StepCase{"X5Y4", 5, 4, 404u, 408u},
        StepCase{"X6Y4", 6, 4, 652u, 656u}, StepCase{"X7Y4", 7, 4, 904u, 908u},
        StepCase{"X4Y5", 4, 5, 404u, 408u}, StepCase{"X5Y5", 5, 5, 544u, 548u},
        StepCase{"X6Y5", 6, 5, 748u, 752u}, StepCase{"X7Y5", 7, 5, 976u, 980u},
        StepCase{"X4Y6", 4, 6, 652u, 656u}, StepCase{"X5Y6", 5, 6, 748u, 752u},
        StepCase{"X6Y6", 6, 6, 904u, 908u}, StepCase{"X7Y6", 7, 6, 76u, 80u},
        StepCase{"X4Y7", 4, 7, 904u, 908u}, StepCase{"X5Y7", 5, 7, 976u, 980u},
        StepCase{"X6Y7", 6, 7, 76u, 80u}, StepCase{"X7Y7", 7, 7, 244u, 248u}),
    NameOf);

}  // namespace
}  // namespace ledcube
