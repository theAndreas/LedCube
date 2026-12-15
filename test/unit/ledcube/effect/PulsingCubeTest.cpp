// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/effect/PulsingCube.h"

#include <gtest/gtest.h>
#include <stdint.h>

#include "ledcube/Frame.h"
#include "ledcube/animation/Animation.h"
#include "test/support/fixtures/unit/ledcube/effect/PulsingCubeFixture.h"

namespace ledcube {
namespace {

// Tests, where the compiler checks it, that it has the members a Player calls,
// of the types Animation.h names.
TEST(PulsingCubeTest, MeetsTheContractOfAnAnimation) {
  static_assert(internal::IsAnimation<PulsingCube>::kValue,
                "PulsingCube is an animation a Player can play");
}

// Tests the cube before a step, the least: the 2 x 2 x 2 voxels about the
// center.
TEST(PulsingCubeTest, StartsAsTheEightVoxelsAboutTheCenter) {
  PulsingCube const cube;
  Frame frame;

  cube.Draw(frame);

  EXPECT_EQ(frame.GetVoxelsXFast(3, 3), 0x18u);
  EXPECT_EQ(frame.GetVoxelsXFast(4, 4), 0x18u);
  EXPECT_EQ(frame.GetVoxelsXFast(2, 3), 0x00u);
}

// Tests a frame lit in full, of which only the edges of the box may stay lit.
TEST(PulsingCubeTest, DarkensWhatItFindsFirst) {
  PulsingCube const cube;
  Frame frame;
  frame.SetVoxels();

  cube.Draw(frame);

  EXPECT_EQ(frame.GetVoxelsXFast(0, 0), 0x00u);
}

// Tests step 3, a voxel grown on each side each step: the edges of the whole
// cube, hollow inside.
TEST(PulsingCubeTest, GrowsToTheEdgesOfTheCube) {
  PulsingCube cube;
  StepBy(cube, 3u);
  Frame frame;

  cube.Draw(frame);

  EXPECT_EQ(frame.GetVoxelsXFast(0, 0), 0xFFu);
  EXPECT_EQ(frame.GetVoxelsXFast(3, 0), 0x81u);
  EXPECT_EQ(frame.GetVoxelsXFast(3, 3), 0x00u);
}

// Tests step 4, a step after the edges: a voxel smaller on each side.
TEST(PulsingCubeTest, ShrinksAgainAfterTheEdges) {
  PulsingCube cube;
  StepBy(cube, 4u);
  Frame frame;

  cube.Draw(frame);

  EXPECT_EQ(frame.GetVoxelsXFast(1, 1), 0x7Eu);
  EXPECT_EQ(frame.GetVoxelsXFast(0, 0), 0x00u);
}

// Tests step 6, which brings it back to the eight voxels about the center,
// against step 5.
TEST(PulsingCubeTest, IsDoneOnceBackAtTheCenter) {
  PulsingCube cube;
  StepBy(cube, 5u);
  ASSERT_FALSE(cube.IsDone());

  cube.Step();

  EXPECT_TRUE(cube.IsDone());
}

// Tests the time of a step, also where the compiler computes it.
TEST(PulsingCubeTest, StepsEach100Milliseconds) {
  static_assert(PulsingCube::GetMillisecondsPerStep() == 100u, "100 ms");

  EXPECT_EQ(PulsingCube::GetMillisecondsPerStep(), 100u);
}

// Tests steps past its end, which leave the eight voxels about the center.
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
