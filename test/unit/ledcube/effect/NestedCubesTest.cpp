// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/effect/NestedCubes.h"

#include <gtest/gtest.h>
#include <stdint.h>

#include "ledcube/Frame.h"
#include "ledcube/animation/Animation.h"
#include "test/support/fixtures/unit/ledcube/effect/NestedCubesFixture.h"
#include "test/support/frames.h"

namespace ledcube {
namespace {

/*!
 * Test that NestedCubes has the members a Player calls, of the types
 * Animation.h names, as the compiler checks.
 */
TEST(NestedCubesTest, MeetsTheContractOfAnAnimation) {
  static_assert(internal::IsAnimation<NestedCubes>::kValue,
                "NestedCubes is an animation a Player can play");
}

/*!
 * Test that before a step the innermost cube, the eight voxels about the
 * center, is lit alone, on a frame it darkens first.
 */
TEST(NestedCubesTest, StartsAsTheInnermostCube) {
  NestedCubes const cubes;
  Frame frame;
  frame.SetVoxels();

  cubes.Draw(frame);

  EXPECT_EQ(CountLit(frame), 8u);
  EXPECT_EQ(frame.GetVoxelsXFast(3, 3), 0x18u);
}

/*!
 * Test that at step 3 all four cubes are lit, each a voxel within the next:
 * their edges along x at y and z 0, 1, 2 and 3.
 */
TEST(NestedCubesTest, LightsAllFourAtStep3) {
  NestedCubes cubes;
  StepBy(cubes, 3u);
  Frame frame;

  cubes.Draw(frame);

  EXPECT_EQ(frame.GetVoxelsXFast(0, 0), 0xFFu);
  EXPECT_EQ(frame.GetVoxelsXFast(1, 1), 0x7Eu);
  EXPECT_EQ(frame.GetVoxelsXFast(2, 2), 0x3Cu);
  EXPECT_EQ(frame.GetVoxelsXFast(3, 3), 0x18u);
}

/*!
 * Test that at step 4, after 4 steps lit, the innermost cube goes out first,
 * while the one about it stays lit.
 */
TEST(NestedCubesTest, PutsOutTheInnermostFirst) {
  NestedCubes cubes;
  StepBy(cubes, 4u);
  Frame frame;

  cubes.Draw(frame);

  EXPECT_EQ(frame.GetVoxelsXFast(3, 3), 0x00u);
  EXPECT_EQ(frame.GetVoxelsXFast(2, 2), 0x3Cu);
}

/*!
 * Test that at step 6 only the outermost cube is lit, the 80 voxels of the
 * edges of the cube.
 */
TEST(NestedCubesTest, LightsTheOutermostLast) {
  NestedCubes cubes;
  StepBy(cubes, 6u);
  Frame frame;

  cubes.Draw(frame);

  EXPECT_EQ(CountLit(frame), 80u);
  EXPECT_EQ(frame.GetVoxelsXFast(0, 0), 0xFFu);
}

/*!
 * Test that it is done dark at step 7 and not at step 6.
 *
 * - After step 6, it is not done.
 * - After step 7, it is, and lights no voxel.
 */
TEST(NestedCubesTest, IsDoneDarkOnceTheOutermostGoesOut) {
  NestedCubes cubes;
  StepBy(cubes, 6u);
  ASSERT_FALSE(cubes.IsDone());
  Frame frame;

  cubes.Step();
  cubes.Draw(frame);

  EXPECT_TRUE(cubes.IsDone());
  EXPECT_EQ(CountLit(frame), 0u);
}

/*!
 * Test that a step takes 80 ms, also where the compiler computes it.
 */
TEST(NestedCubesTest, StepsEach80Milliseconds) {
  static_assert(NestedCubes::GetMillisecondsPerStep() == 80u, "80 ms");

  EXPECT_EQ(NestedCubes::GetMillisecondsPerStep(), 80u);
}

/*!
 * Test that steps past its end leave the cube dark.
 */
TEST(NestedCubesTest, StaysAtItsEnd) {
  NestedCubes cubes;
  StepBy(cubes, 10u);
  Frame frame;

  cubes.Draw(frame);

  EXPECT_TRUE(cubes.IsDone());
  EXPECT_EQ(CountLit(frame), 0u);
}

}  // namespace
}  // namespace ledcube
