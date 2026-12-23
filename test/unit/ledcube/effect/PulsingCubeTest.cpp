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

/*!
 * Test that PulsingCube has the members a Player calls, of the types
 * Animation.h names, as the compiler checks.
 */
TEST(PulsingCubeTest, MeetsTheContractOfAnAnimation) {
  static_assert(internal::IsAnimation<PulsingCube>::kValue,
                "PulsingCube is an animation a Player can play");
}

/*!
 * Test that before a step the cube is the least, the 2 x 2 x 2 voxels about
 * the center.
 */
TEST(PulsingCubeTest, StartsAsTheEightVoxelsAboutTheCenter) {
  PulsingCube const cube;
  Frame frame;

  cube.Draw(frame);

  EXPECT_EQ(frame.GetVoxelsX(3, 3), 0x18u);
  EXPECT_EQ(frame.GetVoxelsX(4, 4), 0x18u);
  EXPECT_EQ(frame.GetVoxelsX(2, 3), 0x00u);
}

/*!
 * Test that drawing on a frame lit in full darkens all of it but the edges
 * of the box.
 */
TEST(PulsingCubeTest, DarkensWhatItFindsFirst) {
  PulsingCube const cube;
  Frame frame;
  frame.SetVoxels();

  cube.Draw(frame);

  EXPECT_EQ(frame.GetVoxelsX(0, 0), 0x00u);
}

/*!
 * Test that at step 3, a voxel grown on each side each step, the box is the
 * edges of the whole cube, hollow inside.
 */
TEST(PulsingCubeTest, GrowsToTheEdgesOfTheCube) {
  PulsingCube cube;
  StepBy(cube, 3u);
  Frame frame;

  cube.Draw(frame);

  EXPECT_EQ(frame.GetVoxelsX(0, 0), 0xFFu);
  EXPECT_EQ(frame.GetVoxelsX(3, 0), 0x81u);
  EXPECT_EQ(frame.GetVoxelsX(3, 3), 0x00u);
}

/*!
 * Test that at step 4, a step after the edges, the box is a voxel smaller on
 * each side.
 */
TEST(PulsingCubeTest, ShrinksAgainAfterTheEdges) {
  PulsingCube cube;
  StepBy(cube, 4u);
  Frame frame;

  cube.Draw(frame);

  EXPECT_EQ(frame.GetVoxelsX(1, 1), 0x7Eu);
  EXPECT_EQ(frame.GetVoxelsX(0, 0), 0x00u);
}

/*!
 * Test that it is done at step 6, which brings it back to the eight voxels
 * about the center, and not at step 5.
 *
 * - After step 5, it is not done.
 * - After step 6, it is.
 */
TEST(PulsingCubeTest, IsDoneOnceBackAtTheCenter) {
  PulsingCube cube;
  StepBy(cube, 5u);
  ASSERT_FALSE(cube.IsDone());

  cube.Step();

  EXPECT_TRUE(cube.IsDone());
}

/*!
 * Test that a step takes 100 ms where it is made with no time of its own.
 */
TEST(PulsingCubeTest, StepsEach100Milliseconds) {
  PulsingCube const effect{};

  EXPECT_EQ(effect.GetMillisecondsPerStep(), 100u);
}

/*!
 * Test that a step takes the time it is made with.
 */
TEST(PulsingCubeTest, StepsEachTimeItIsMadeWith) {
  PulsingCube const effect{25u};

  EXPECT_EQ(effect.GetMillisecondsPerStep(), 25u);
}

/*!
 * Test that steps past its end leave the eight voxels about the center.
 */
TEST(PulsingCubeTest, StaysAtItsEnd) {
  PulsingCube cube;
  StepBy(cube, 8u);
  Frame frame;

  cube.Draw(frame);

  EXPECT_TRUE(cube.IsDone());
  EXPECT_EQ(frame.GetVoxelsX(3, 3), 0x18u);
}

}  // namespace
}  // namespace ledcube
