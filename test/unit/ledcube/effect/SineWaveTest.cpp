// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/effect/SineWave.h"

#include <Utl.h>
#include <gtest/gtest.h>
#include <stdint.h>
#include <utl/status.h>

#include "Arduino.h"
#include "avr/io.h"
#include "ledcube/Frame.h"
#include "ledcube/LedCube.h"
#include "ledcube/animation/Player.h"
#include "test/support/fixtures/unit/ledcube/effect/SineWaveFixture.h"

namespace ledcube {
namespace {

// Tests the wave before a step, a column (x, y) read as a byte, bit z for the
// voxel at z: each holds one voxel, at the height of the wave there.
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

// Tests a frame lit in full, of which one voxel a column stays lit.
TEST(SineWaveTest, DarkensWhatTheFrameHeldBefore) {
  SineWave wave;
  Frame frame;
  frame.SetVoxels();
  StepFor(wave, 0u);

  wave.Draw(frame);

  EXPECT_EQ(frame.GetVoxelsZFast(3, 3), 0x01u);
  EXPECT_EQ(frame.GetVoxelsZFast(0, 3), 0x40u);
}

// Tests 400 ms, 100 steps: the column (3, 3) at the top, (5, 1) at the bottom.
TEST(SineWaveTest, RaisesTheWaveWithTheTime) {
  SineWave wave;
  Frame frame;
  StepFor(wave, 400u);

  wave.Draw(frame);

  EXPECT_EQ(frame.GetVoxelsZFast(3, 3), 0x80u);
  EXPECT_EQ(frame.GetVoxelsZFast(2, 3), 0x08u);
  EXPECT_EQ(frame.GetVoxelsZFast(5, 1), 0x01u);
}

// Tests the column (2, 3), 56 steps of 4 ms farther out than (3, 3): it reaches
// the height (3, 3) had 224 ms later.
TEST(SineWaveTest, MovesTheWaveOutward) {
  SineWave wave;
  Frame frame;
  StepFor(wave, 400u + 224u);

  wave.Draw(frame);

  EXPECT_EQ(frame.GetVoxelsZFast(2, 3), 0x80u);
}

// Tests 1024 ms after 400 ms, a turn of the phase: the columns as at 400 ms.
TEST(SineWaveTest, RepeatsTheWaveEach1024Milliseconds) {
  SineWave wave;
  Frame frame;
  StepFor(wave, 1024u + 400u);

  wave.Draw(frame);

  EXPECT_EQ(frame.GetVoxelsZFast(3, 3), 0x80u);
  EXPECT_EQ(frame.GetVoxelsZFast(2, 3), 0x08u);
}

// Tests the time of a step, also where the compiler computes it.
TEST(SineWaveTest, StepsEachFourMilliseconds) {
  static_assert(SineWave::GetMillisecondsPerStep() == 4u, "4 ms");
  EXPECT_EQ(SineWave::GetMillisecondsPerStep(), 4u);
}

// Tests a wave, which runs on and on: its end is the Playlist's seconds.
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

// Tests the wave as a sketch plays it, in a Player on a running cube: an update
// hands the cube a frame.
TEST_F(SineWaveOnTheCubeTest, PlaysInAPlayer) {
  LedCube<11, 13, 10> cube;
  cube.Begin();
  ASSERT_EQ(cube.Start(), utl::Status::Ok());
  Player<SineWave> player;
  player.Start<SineWave>();

  EXPECT_EQ(player.Update(cube, 400u), utl::Status::Ok());

  EXPECT_TRUE(cube.next_frame_ready());
}

// Tests each column of a quarter at the step that equals its distance: still in
// layer 3.
TEST_P(SineWaveStepTest, HoldsTheColumnBelowTheMiddleUpToItsDistance) {
  StepCase const& sample{GetParam()};
  SineWave wave;
  Frame frame;
  StepFor(wave, sample.last_below);

  wave.Draw(frame);

  EXPECT_EQ(frame.GetVoxelsZFast(sample.x, sample.y), 0x08u);
}

// Tests each column of a quarter a step, 4 ms, later: in layer 4.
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
