// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/effect/PendulumWave.h"

#include <gtest/gtest.h>
#include <stdint.h>

#include "ledcube/Frame.h"
#include "ledcube/animation/Animation.h"

namespace ledcube {
namespace {

static_assert(internal::IsAnimation<PendulumWave>::kValue,
              "PendulumWave is an animation a Player can play");

void StepBy(PendulumWave& wave, uint16_t steps) {
  for (uint16_t i{0u}; i < steps; i++) {
    wave.Step();
  }
}

// Each pendulum is the column at its x and the y it has swung to, every
// layer: at the start all hang at y 4.
TEST(PendulumWaveTest, StartsWithEveryPendulumAtRest) {
  PendulumWave const wave;
  Frame frame;

  wave.Draw(frame);

  EXPECT_EQ(frame.GetVoxelsXFast(4, 0), 0xFFu);
  EXPECT_EQ(frame.GetVoxelsXFast(4, 7), 0xFFu);
  EXPECT_EQ(frame.GetVoxelsXFast(3, 0), 0x00u);
}

TEST(PendulumWaveTest, DarkensWhatItFindsFirst) {
  PendulumWave const wave;
  Frame frame;
  frame.SetVoxels();

  wave.Draw(frame);

  EXPECT_EQ(frame.GetVoxelsXFast(0, 0), 0x00u);
}

// The pendulum at x swings 8 + x times a round: after 16 steps the one at
// x 0 is back at rest, the one at x 3 at the far side, y 0.
TEST(PendulumWaveTest, SwingsEachPendulumAtItsOwnPace) {
  PendulumWave wave;
  StepBy(wave, 16u);
  Frame frame;

  wave.Draw(frame);

  EXPECT_EQ(frame.GetVoxelsYFast(0, 0), 0x10u);
  EXPECT_EQ(frame.GetVoxelsYFast(3, 0), 0x01u);
  EXPECT_EQ(frame.GetVoxelsYFast(1, 0), 0x04u);
}

TEST(PendulumWaveTest, IsNotDoneBeforeTheyMeetAgain) {
  PendulumWave wave;

  StepBy(wave, 255u);

  EXPECT_FALSE(wave.IsDone());
}

TEST(PendulumWaveTest, IsDoneOnceTheyMeetAgainAfterARound) {
  PendulumWave wave;
  StepBy(wave, 256u);
  Frame frame;

  wave.Draw(frame);

  EXPECT_TRUE(wave.IsDone());
  EXPECT_EQ(frame.GetVoxelsXFast(4, 0), 0xFFu);
}

TEST(PendulumWaveTest, StaysAtItsEnd) {
  PendulumWave wave;
  StepBy(wave, 300u);
  Frame frame;

  wave.Draw(frame);

  EXPECT_TRUE(wave.IsDone());
  EXPECT_EQ(frame.GetVoxelsXFast(4, 0), 0xFFu);
}

TEST(PendulumWaveTest, StepsEach40Milliseconds) {
  static_assert(PendulumWave::GetMillisecondsPerStep() == 40u, "40 ms");
  EXPECT_EQ(PendulumWave::GetMillisecondsPerStep(), 40u);
}

}  // namespace
}  // namespace ledcube
