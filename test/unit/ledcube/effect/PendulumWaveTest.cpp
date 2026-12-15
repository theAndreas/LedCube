// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/effect/PendulumWave.h"

#include <gtest/gtest.h>
#include <stdint.h>

#include "ledcube/Frame.h"
#include "ledcube/animation/Animation.h"
#include "test/support/fixtures/unit/ledcube/effect/PendulumWaveFixture.h"

namespace ledcube {
namespace {

// Tests, where the compiler checks it, that it has the members a Player calls,
// of the types Animation.h names.
TEST(PendulumWaveTest, MeetsTheContractOfAnAnimation) {
  static_assert(internal::IsAnimation<PendulumWave>::kValue,
                "PendulumWave is an animation a Player can play");
}

// Tests the pendulums before a step, each the column at its x and the y it has
// swung to, every layer: all are let go together from y 7.
TEST(PendulumWaveTest, StartsWithEveryPendulumAtOneSide) {
  PendulumWave const wave;
  Frame frame;

  wave.Draw(frame);

  EXPECT_EQ(frame.GetVoxelsXFast(7, 0), 0xFFu);
  EXPECT_EQ(frame.GetVoxelsXFast(7, 7), 0xFFu);
  EXPECT_EQ(frame.GetVoxelsXFast(6, 0), 0x00u);
}

// Tests a frame lit in full, of which only the pendulums may stay lit.
TEST(PendulumWaveTest, DarkensWhatItFindsFirst) {
  PendulumWave const wave;
  Frame frame;
  frame.SetVoxels();

  wave.Draw(frame);

  EXPECT_EQ(frame.GetVoxelsXFast(0, 0), 0x00u);
}

// Tests 16 steps: the pendulum at x swings 8 + x times a round, so the ones at
// x 0, 3, 4 and 7 have swung to y 0, 2, 4 and 7, a wave.
TEST(PendulumWaveTest, SwingsEachPendulumAtItsOwnPace) {
  PendulumWave wave;
  StepBy(wave, 16u);
  Frame frame;

  wave.Draw(frame);

  EXPECT_EQ(frame.GetVoxelsYFast(0, 0), 0x01u);
  EXPECT_EQ(frame.GetVoxelsYFast(3, 0), 0x04u);
  EXPECT_EQ(frame.GetVoxelsYFast(4, 0), 0x10u);
  EXPECT_EQ(frame.GetVoxelsYFast(7, 0), 0x80u);
}

// Tests step 128, halfway through the round: the even pendulums back at y 7,
// the odd ones at y 0, two rows.
TEST(PendulumWaveTest, FormsTwoRowsHalfwayThrough) {
  PendulumWave wave;
  StepBy(wave, 128u);
  Frame frame;

  wave.Draw(frame);

  EXPECT_EQ(frame.GetVoxelsXFast(7, 0), 0x55u);
  EXPECT_EQ(frame.GetVoxelsXFast(0, 0), 0xAAu);
}

// Tests step 255, the last before the round ends.
TEST(PendulumWaveTest, IsNotDoneBeforeTheyMeetAgain) {
  PendulumWave wave;

  StepBy(wave, 255u);

  EXPECT_FALSE(wave.IsDone());
}

// Tests step 256, the end of the round, at which all are back at y 7.
TEST(PendulumWaveTest, IsDoneOnceTheyMeetAgainAfterARound) {
  PendulumWave wave;
  StepBy(wave, 256u);
  Frame frame;

  wave.Draw(frame);

  EXPECT_TRUE(wave.IsDone());
  EXPECT_EQ(frame.GetVoxelsXFast(7, 0), 0xFFu);
}

// Tests steps past its end, which leave every pendulum at y 7.
TEST(PendulumWaveTest, StaysAtItsEnd) {
  PendulumWave wave;
  StepBy(wave, 300u);
  Frame frame;

  wave.Draw(frame);

  EXPECT_TRUE(wave.IsDone());
  EXPECT_EQ(frame.GetVoxelsXFast(7, 0), 0xFFu);
}

// Tests the time of a step, also where the compiler computes it.
TEST(PendulumWaveTest, StepsEach40Milliseconds) {
  static_assert(PendulumWave::GetMillisecondsPerStep() == 40u, "40 ms");
  EXPECT_EQ(PendulumWave::GetMillisecondsPerStep(), 40u);
}

}  // namespace
}  // namespace ledcube
