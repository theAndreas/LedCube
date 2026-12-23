// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/effect/BouncingBall.h"

#include <gtest/gtest.h>
#include <stdint.h>

#include "ledcube/Frame.h"
#include "ledcube/animation/Animation.h"
#include "test/support/fixtures/unit/ledcube/effect/BouncingBallFixture.h"

namespace ledcube {
namespace {

/*!
 * Test that it has, where the compiler checks it, the members a Player calls,
 * of the types Animation.h names.
 */
TEST(BouncingBallTest, MeetsTheContractOfAnAnimation) {
  static_assert(internal::IsAnimation<BouncingBall>::kValue,
                "BouncingBall is an animation a Player can play");
}

/*!
 * Test that the ball before a step is the 2 x 2 x 2 voxels about the central
 * axis, its bottom in layer 6.
 */
TEST(BouncingBallTest, StartsAtTheTop) {
  BouncingBall const ball;
  Frame frame;

  ball.Draw(frame);

  EXPECT_EQ(frame.GetVoxelsX(3, 6), 0x18u);
  EXPECT_EQ(frame.GetVoxelsX(4, 7), 0x18u);
  EXPECT_EQ(frame.GetVoxelsX(3, 5), 0x00u);
}

/*!
 * Test that drawing on a frame lit in full darkens all of it but the ball.
 */
TEST(BouncingBallTest, DarkensWhatItFindsFirst) {
  BouncingBall const ball;
  Frame frame;
  frame.SetVoxels();

  ball.Draw(frame);

  EXPECT_EQ(frame.GetVoxelsX(0, 0), 0x00u);
}

/*!
 * Test that after 10 steps of a speed that grows by 1 of 64ths of a voxel each,
 * the ball has fallen 55, to a height of 329, layer 5.
 */
TEST(BouncingBallTest, FallsFasterAndFaster) {
  BouncingBall ball;
  StepBy(ball, 10u);
  Frame frame;

  ball.Draw(frame);

  EXPECT_EQ(frame.GetVoxelsX(3, 5), 0x18u);
  EXPECT_EQ(frame.GetVoxelsX(3, 7), 0x00u);
}

/*!
 * Test that after 24 steps the ball's bottom is at a height of 84, still
 * layer 1.
 */
TEST(BouncingBallTest, IsAboveTheBottomAfter24Steps) {
  BouncingBall ball;
  StepBy(ball, 24u);
  Frame frame;

  ball.Draw(frame);

  EXPECT_EQ(frame.GetVoxelsX(3, 1), 0x18u);
  EXPECT_EQ(frame.GetVoxelsX(3, 0), 0x00u);
}

/*!
 * Test that at step 28, at which the ball would pass the bottom, it bounces
 * there instead, in layers 0 and 1.
 */
TEST(BouncingBallTest, HitsTheBottomAfter28Steps) {
  BouncingBall ball;
  StepBy(ball, 28u);
  Frame frame;

  ball.Draw(frame);

  EXPECT_EQ(frame.GetVoxelsX(3, 0), 0x18u);
  EXPECT_EQ(frame.GetVoxelsX(3, 1), 0x18u);
}

/*!
 * Test that 10 steps after the bounce, at three quarters of its speed, 21 of
 * 28, the ball is at a height of 155, layer 2.
 */
TEST(BouncingBallTest, BouncesUpAtThreeQuartersOfItsSpeed) {
  BouncingBall ball;
  StepBy(ball, 38u);
  Frame frame;

  ball.Draw(frame);

  EXPECT_EQ(frame.GetVoxelsX(3, 2), 0x18u);
  EXPECT_EQ(frame.GetVoxelsX(3, 1), 0x00u);
}

/*!
 * Test that at step 97, the last before it comes to rest, the ball is not done.
 */
TEST(BouncingBallTest, IsNotDoneWhileItStillBounces) {
  BouncingBall ball;

  StepBy(ball, 97u);

  EXPECT_FALSE(ball.IsDone());
}

/*!
 * Test that at step 98, its third bounce, the ball is done: 10 of 64ths a step,
 * which rises 45 of them, is too slow to rise a voxel, so it comes to rest.
 */
TEST(BouncingBallTest, IsDoneOnceItComesToRestOnTheBottom) {
  BouncingBall ball;

  StepBy(ball, 98u);

  EXPECT_TRUE(ball.IsDone());
}

/*!
 * Test that steps past its end leave the ball at rest on the bottom.
 */
TEST(BouncingBallTest, StaysAtItsEnd) {
  BouncingBall ball;
  StepBy(ball, 150u);
  Frame frame;

  ball.Draw(frame);

  EXPECT_TRUE(ball.IsDone());
  EXPECT_EQ(frame.GetVoxelsX(3, 0), 0x18u);
}

/*!
 * Test that a step takes 20 ms where it is made with no time of its own.
 */
TEST(BouncingBallTest, StepsEach20Milliseconds) {
  BouncingBall const effect{};

  EXPECT_EQ(effect.GetMillisecondsPerStep(), 20u);
}

/*!
 * Test that a step takes the time it is made with.
 */
TEST(BouncingBallTest, StepsEachTimeItIsMadeWith) {
  BouncingBall const effect{25u};

  EXPECT_EQ(effect.GetMillisecondsPerStep(), 25u);
}

}  // namespace
}  // namespace ledcube
