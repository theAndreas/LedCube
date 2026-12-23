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

/*!
 * Test that PendulumWave has the members a Player calls, of the types
 * Animation.h names, as the compiler checks.
 */
TEST(PendulumWaveTest, MeetsTheContractOfAnAnimation) {
  static_assert(internal::IsAnimation<PendulumWave>::kValue,
                "PendulumWave is an animation a Player can play");
}

/*!
 * Test that before a step each pendulum, the column at its x and the y it
 * has swung to, every layer, is at y 7: all are let go together from there.
 */
TEST(PendulumWaveTest, StartsWithEveryPendulumAtOneSide) {
  PendulumWave const wave;
  Frame frame;

  wave.Draw(frame);

  EXPECT_EQ(frame.GetVoxelsX(7, 0), 0xFFu);
  EXPECT_EQ(frame.GetVoxelsX(7, 7), 0xFFu);
  EXPECT_EQ(frame.GetVoxelsX(6, 0), 0x00u);
}

/*!
 * Test that drawing on a frame lit in full darkens all of it but the
 * pendulums.
 */
TEST(PendulumWaveTest, DarkensWhatItFindsFirst) {
  PendulumWave const wave;
  Frame frame;
  frame.SetVoxels();

  wave.Draw(frame);

  EXPECT_EQ(frame.GetVoxelsX(0, 0), 0x00u);
}

/*!
 * Test that after 16 steps the pendulums at x 0, 3, 4 and 7 have swung to
 * y 0, 2, 4 and 7, a wave, as the pendulum at x swings 8 + x times a round.
 */
TEST(PendulumWaveTest, SwingsEachPendulumAtItsOwnPace) {
  PendulumWave wave;
  StepBy(wave, 16u);
  Frame frame;

  wave.Draw(frame);

  EXPECT_EQ(frame.GetVoxelsY(0, 0), 0x01u);
  EXPECT_EQ(frame.GetVoxelsY(3, 0), 0x04u);
  EXPECT_EQ(frame.GetVoxelsY(4, 0), 0x10u);
  EXPECT_EQ(frame.GetVoxelsY(7, 0), 0x80u);
}

/*!
 * Test that at step 128, halfway through the round, the even pendulums are
 * back at y 7 and the odd ones at y 0, two rows.
 */
TEST(PendulumWaveTest, FormsTwoRowsHalfwayThrough) {
  PendulumWave wave;
  StepBy(wave, 128u);
  Frame frame;

  wave.Draw(frame);

  EXPECT_EQ(frame.GetVoxelsX(7, 0), 0x55u);
  EXPECT_EQ(frame.GetVoxelsX(0, 0), 0xAAu);
}

/*!
 * Test that it is not done at step 255, the last before the round ends.
 */
TEST(PendulumWaveTest, IsNotDoneBeforeTheyMeetAgain) {
  PendulumWave wave;

  StepBy(wave, 255u);

  EXPECT_FALSE(wave.IsDone());
}

/*!
 * Test that at step 256, the end of the round, it is done and all are back
 * at y 7.
 */
TEST(PendulumWaveTest, IsDoneOnceTheyMeetAgainAfterARound) {
  PendulumWave wave;
  StepBy(wave, 256u);
  Frame frame;

  wave.Draw(frame);

  EXPECT_TRUE(wave.IsDone());
  EXPECT_EQ(frame.GetVoxelsX(7, 0), 0xFFu);
}

/*!
 * Test that steps past its end leave every pendulum at y 7.
 */
TEST(PendulumWaveTest, StaysAtItsEnd) {
  PendulumWave wave;
  StepBy(wave, 300u);
  Frame frame;

  wave.Draw(frame);

  EXPECT_TRUE(wave.IsDone());
  EXPECT_EQ(frame.GetVoxelsX(7, 0), 0xFFu);
}

/*!
 * Test that a step takes 40 ms where it is made with no time of its own.
 */
TEST(PendulumWaveTest, StepsEach40Milliseconds) {
  PendulumWave const effect{};

  EXPECT_EQ(effect.GetMillisecondsPerStep(), 40u);
}

/*!
 * Test that a step takes the time it is made with.
 */
TEST(PendulumWaveTest, StepsEachTimeItIsMadeWith) {
  PendulumWave const effect{25u};

  EXPECT_EQ(effect.GetMillisecondsPerStep(), 25u);
}

}  // namespace
}  // namespace ledcube
