// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/effect/PulsingCube.h"

#include <gtest/gtest.h>
#include <stdint.h>

#include "ledcube/Frame.h"
#include "ledcube/animation/Animation.h"

namespace ledcube {
namespace {

static_assert(internal::IsAnimation<PulsingCube>::kValue,
              "PulsingCube is an animation a Player can play");

void StepBy(PulsingCube& cube, uint8_t steps) {
  for (uint8_t i{0u}; i < steps; i++) {
    cube.Step();
  }
}

TEST(PulsingCubeTest, StartsAsTheEightVoxelsAboutTheCenter) {
  PulsingCube const cube;
  Frame frame;

  cube.Draw(frame);

  EXPECT_EQ(frame.GetVoxelsXFast(3, 3), 0x18u);
  EXPECT_EQ(frame.GetVoxelsXFast(4, 4), 0x18u);
  EXPECT_EQ(frame.GetVoxelsXFast(2, 3), 0x00u);
}

TEST(PulsingCubeTest, DarkensWhatItFindsFirst) {
  PulsingCube const cube;
  Frame frame;
  frame.SetVoxels();

  cube.Draw(frame);

  EXPECT_EQ(frame.GetVoxelsXFast(0, 0), 0x00u);
}

TEST(PulsingCubeTest, GrowsToTheEdgesOfTheCube) {
  PulsingCube cube;
  StepBy(cube, 3u);
  Frame frame;

  cube.Draw(frame);

  EXPECT_EQ(frame.GetVoxelsXFast(0, 0), 0xFFu);
  EXPECT_EQ(frame.GetVoxelsXFast(3, 0), 0x81u);
  EXPECT_EQ(frame.GetVoxelsXFast(3, 3), 0x00u);
}

TEST(PulsingCubeTest, ShrinksAgainAfterTheEdges) {
  PulsingCube cube;
  StepBy(cube, 4u);
  Frame frame;

  cube.Draw(frame);

  EXPECT_EQ(frame.GetVoxelsXFast(1, 1), 0x7Eu);
  EXPECT_EQ(frame.GetVoxelsXFast(0, 0), 0x00u);
}

TEST(PulsingCubeTest, IsDoneOnceBackAtTheCenter) {
  PulsingCube cube;
  StepBy(cube, 5u);
  ASSERT_FALSE(cube.IsDone());

  cube.Step();

  EXPECT_TRUE(cube.IsDone());
}

TEST(PulsingCubeTest, StepsEach100Milliseconds) {
  static_assert(PulsingCube::GetMillisecondsPerStep() == 100u, "100 ms");

  EXPECT_EQ(PulsingCube::GetMillisecondsPerStep(), 100u);
}

TEST(PulsingCubeTest, StaysAtItsEnd) {
  PulsingCube cube;
  StepBy(cube, 8u);
  Frame frame;

  cube.Draw(frame);

  EXPECT_TRUE(cube.IsDone());
  EXPECT_EQ(frame.GetVoxelsXFast(3, 3), 0x18u);
}

}  // namespace
}  // namespace ledcube
