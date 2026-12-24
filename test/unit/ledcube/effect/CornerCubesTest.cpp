// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/effect/CornerCubes.h"

#include <gtest/gtest.h>

#include "ledcube/Frame.h"
#include "ledcube/animation/Animation.h"
#include "test/support/frames.h"
#include "test/support/stepping.h"

namespace ledcube {
namespace {

/*!
 * Test that CornerCubes has the members a Player calls, of the types
 * Animation.h names, as the compiler checks.
 */
TEST(CornerCubesTest, MeetsTheContractOfAnAnimation) {
  static_assert(internal::IsAnimation<CornerCubes>::kValue,
                "CornerCubes is an animation a Player can play");
}

/*!
 * Test that it starts with a cube of 8 voxels in each corner.
 */
TEST(CornerCubesTest, StartsInTheEightCorners) {
  CornerCubes const effect;
  Frame frame;

  effect.Draw(frame);

  EXPECT_EQ(CountLit(frame), 64u);
  EXPECT_EQ(frame.GetVoxelsX(0u, 0u), 0xC3u);
  EXPECT_EQ(frame.GetVoxelsX(7u, 7u), 0xC3u);
  EXPECT_EQ(LitLayers(frame), 0xC3u);
}

/*!
 * Test that a step into each axis the cubes are a voxel nearer along it alone.
 */
TEST(CornerCubesTest, SlidesAlongXThenYThenZ) {
  CornerCubes effect;
  Frame along_x;
  Frame along_y;
  Frame along_z;

  effect.Step();
  effect.Draw(along_x);
  StepBy(effect, 6u);
  effect.Draw(along_y);
  StepBy(effect, 6u);
  effect.Draw(along_z);

  EXPECT_EQ(along_x.GetVoxelsX(0u, 0u), 0x66u);
  EXPECT_EQ(along_y.GetVoxelsY(0u, 0u), 0x66u);
  EXPECT_EQ(along_y.GetVoxelsX(1u, 0u), 0xC3u);
  EXPECT_EQ(along_z.GetVoxelsZ(0u, 0u), 0x66u);
}

/*!
 * Test that 3 steps in the two cubes of an edge lie in one another, in its
 * middle.
 */
TEST(CornerCubesTest, PassesThroughTheMiddleOfAnEdge) {
  CornerCubes effect;
  StepBy(effect, 3u);
  Frame frame;

  effect.Draw(frame);

  EXPECT_EQ(frame.GetVoxelsX(0u, 0u), 0x18u);
  EXPECT_EQ(CountLit(frame), 32u);
}

/*!
 * Test that it ends as it started.
 */
TEST(CornerCubesTest, EndsInTheCorners) {
  CornerCubes effect;
  StepBy(effect, 18u);
  Frame frame;

  effect.Draw(frame);

  EXPECT_EQ(CountLit(frame), 64u);
  EXPECT_EQ(LitLayers(frame), 0xC3u);
}

/*!
 * Test that it is done after 18 steps and not a step before, and stays as it
 * is then.
 */
TEST(CornerCubesTest, IsDoneAfter18Steps) {
  CornerCubes effect;
  StepBy(effect, 17u);
  bool const done_before{effect.IsDone()};
  Frame end;
  Frame later;

  effect.Step();
  bool const done{effect.IsDone()};
  effect.Draw(end);
  StepBy(effect, 3u);
  effect.Draw(later);

  EXPECT_FALSE(done_before);
  EXPECT_TRUE(done);
  EXPECT_TRUE(effect.IsDone());
  EXPECT_EQ(CountDiffering(end, later), 0u);
}

/*!
 * Test that 5 steps in it draws the same on a frame with every voxel lit as on
 * a dark one.
 */
TEST(CornerCubesTest, DarkensTheFrameFirst) {
  CornerCubes effect;
  StepBy(effect, 5u);
  Frame dark;
  Frame lit;
  lit.SetVoxels();

  effect.Draw(dark);
  effect.Draw(lit);

  EXPECT_EQ(CountDiffering(dark, lit), 0u);
}

/*!
 * Test that a step takes 80 ms where it is made with no time of its own.
 */
TEST(CornerCubesTest, StepsEach80Milliseconds) {
  CornerCubes const effect;

  EXPECT_EQ(effect.GetMillisecondsPerStep(), 80u);
}

/*!
 * Test that a step takes the time it is made with.
 */
TEST(CornerCubesTest, StepsEachTimeItIsMadeWith) {
  CornerCubes const effect{25u};

  EXPECT_EQ(effect.GetMillisecondsPerStep(), 25u);
}

}  // namespace
}  // namespace ledcube
