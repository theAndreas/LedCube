// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/effect/BouncingBall.h"

#include <gtest/gtest.h>
#include <stdint.h>

#include "ledcube/Frame.h"
#include "ledcube/animation/Animation.h"

namespace ledcube {
namespace {

static_assert(internal::IsAnimation<BouncingBall>::kValue,
              "BouncingBall is an animation a Player can play");

void StepBy(BouncingBall& ball, uint8_t steps) {
  for (uint8_t i{0u}; i < steps; i++) {
    ball.Step();
  }
}

// The ball is the 2 x 2 x 2 voxels about the central axis, its bottom at z.
TEST(BouncingBallTest, StartsAtTheTop) {
  BouncingBall const ball;
  Frame frame;

  ball.Draw(frame);

  EXPECT_EQ(frame.GetVoxelsXFast(3, 6), 0x18u);
  EXPECT_EQ(frame.GetVoxelsXFast(4, 7), 0x18u);
  EXPECT_EQ(frame.GetVoxelsXFast(3, 5), 0x00u);
}

TEST(BouncingBallTest, DarkensWhatItFindsFirst) {
  BouncingBall const ball;
  Frame frame;
  frame.SetVoxels();

  ball.Draw(frame);

  EXPECT_EQ(frame.GetVoxelsXFast(0, 0), 0x00u);
}

// A speed that grows by 1 of 64ths of a voxel each step: after 10 steps it
// has fallen 55, to a height of 329, layer 5.
TEST(BouncingBallTest, FallsFasterAndFaster) {
  BouncingBall ball;
  StepBy(ball, 10u);
  Frame frame;

  ball.Draw(frame);

  EXPECT_EQ(frame.GetVoxelsXFast(3, 5), 0x18u);
  EXPECT_EQ(frame.GetVoxelsXFast(3, 7), 0x00u);
}

// After 24 steps its bottom is at a height of 84, still layer 1.
TEST(BouncingBallTest, IsAboveTheBottomAfter24Steps) {
  BouncingBall ball;
  StepBy(ball, 24u);
  Frame frame;

  ball.Draw(frame);

  EXPECT_EQ(frame.GetVoxelsXFast(3, 1), 0x18u);
  EXPECT_EQ(frame.GetVoxelsXFast(3, 0), 0x00u);
}

TEST(BouncingBallTest, HitsTheBottomAfter28Steps) {
  BouncingBall ball;
  StepBy(ball, 28u);
  Frame frame;

  ball.Draw(frame);

  EXPECT_EQ(frame.GetVoxelsXFast(3, 0), 0x18u);
  EXPECT_EQ(frame.GetVoxelsXFast(3, 1), 0x18u);
}

// It bounces off at three quarters of its speed, 21 of 28: 10 steps on it is
// at a height of 155, layer 2.
TEST(BouncingBallTest, BouncesUpAtThreeQuartersOfItsSpeed) {
  BouncingBall ball;
  StepBy(ball, 38u);
  Frame frame;

  ball.Draw(frame);

  EXPECT_EQ(frame.GetVoxelsXFast(3, 2), 0x18u);
  EXPECT_EQ(frame.GetVoxelsXFast(3, 1), 0x00u);
}

TEST(BouncingBallTest, IsNotDoneWhileItStillBounces) {
  BouncingBall ball;

  StepBy(ball, 97u);

  EXPECT_FALSE(ball.IsDone());
}

// Its third bounce would be 10 of 64ths a step, which rises 45 of them, too
// slow to rise a voxel: it comes to rest.
TEST(BouncingBallTest, IsDoneOnceItComesToRestOnTheBottom) {
  BouncingBall ball;

  StepBy(ball, 98u);

  EXPECT_TRUE(ball.IsDone());
}

TEST(BouncingBallTest, StaysAtItsEnd) {
  BouncingBall ball;
  StepBy(ball, 150u);
  Frame frame;

  ball.Draw(frame);

  EXPECT_TRUE(ball.IsDone());
  EXPECT_EQ(frame.GetVoxelsXFast(3, 0), 0x18u);
}

TEST(BouncingBallTest, StepsEach20Milliseconds) {
  static_assert(BouncingBall::GetMillisecondsPerStep() == 20u, "20 ms");
  EXPECT_EQ(BouncingBall::GetMillisecondsPerStep(), 20u);
}

}  // namespace
}  // namespace ledcube
