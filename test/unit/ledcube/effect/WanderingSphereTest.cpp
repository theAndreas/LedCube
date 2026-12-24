// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/effect/WanderingSphere.h"

#include <gtest/gtest.h>

#include "ledcube/Frame.h"
#include "ledcube/animation/Animation.h"
#include "test/support/frames.h"
#include "test/support/stepping.h"

namespace ledcube {
namespace {

/*!
 * Test that WanderingSphere has the members a Player calls, of the types
 * Animation.h names, as the compiler checks.
 */
TEST(WanderingSphereTest, MeetsTheContractOfAnAnimation) {
  static_assert(internal::IsAnimation<WanderingSphere>::kValue,
                "WanderingSphere is an animation a Player can play");
}

/*!
 * Test that at the start its middle lies at x 5.5, y 3.5, and half a turn later
 * at x 1.5: the voxels at x 3 to 7, then at x 0 to 3.
 */
TEST(WanderingSphereTest, CirclesAboutTheAxis) {
  WanderingSphere effect;
  Frame start;
  Frame half;

  effect.Draw(start);
  StepBy(effect, 32u);
  effect.Draw(half);

  EXPECT_EQ(LitPlanesAlongX(start), 0xF0u);
  EXPECT_EQ(LitPlanesAlongX(half), 0x0Fu);
}

/*!
 * Test that a quarter turn on its middle lies at x 3.5, y 5.5: at its least
 * there, it is the 2 x 2 x 2 voxels about it.
 */
TEST(WanderingSphereTest, CirclesAlongYAsWell) {
  WanderingSphere effect;
  StepBy(effect, 16u);
  Frame frame;

  effect.Draw(frame);

  EXPECT_EQ(frame.GetVoxel(3u, 5u, 3u), 1u);
  EXPECT_EQ(frame.GetVoxel(4u, 6u, 4u), 1u);
}

/*!
 * Test that at the start, with a radius of 2.5 voxels, the voxel at its middle
 * is dark and one 2 beside it lit.
 */
TEST(WanderingSphereTest, IsHollow) {
  WanderingSphere const effect;
  Frame frame;

  effect.Draw(frame);

  EXPECT_EQ(frame.GetVoxel(5u, 3u, 3u), 0u);
  EXPECT_EQ(frame.GetVoxel(7u, 3u, 3u), 1u);
}

/*!
 * Test that its voxels are more at a third of a half swing, 5 steps in, than 16
 * steps in, where its radius is the least.
 */
TEST(WanderingSphereTest, GrowsAndShrinks) {
  WanderingSphere effect;
  Frame large;
  Frame small;

  StepBy(effect, 5u);
  effect.Draw(large);
  StepBy(effect, 11u);
  effect.Draw(small);

  EXPECT_GT(CountLit(large), CountLit(small));
  EXPECT_EQ(CountLit(small), 8u);
}

/*!
 * Test that it, which runs on and on, is never done: its end is the Playlist's
 * seconds.
 */
TEST(WanderingSphereTest, IsNeverDone) {
  static_assert(!WanderingSphere::IsDone(), "it runs on");
  EXPECT_FALSE(WanderingSphere::IsDone());
}

/*!
 * Test that 5 steps in it draws the same on a frame with every voxel lit as on
 * a dark one.
 */
TEST(WanderingSphereTest, DarkensTheFrameFirst) {
  WanderingSphere effect;
  StepBy(effect, 5u);
  Frame dark;
  Frame lit;
  lit.SetVoxels();

  effect.Draw(dark);
  effect.Draw(lit);

  EXPECT_EQ(CountDiffering(dark, lit), 0u);
}

/*!
 * Test that a step takes 40 ms where it is made with no time of its own.
 */
TEST(WanderingSphereTest, StepsEach40Milliseconds) {
  WanderingSphere const effect;

  EXPECT_EQ(effect.GetMillisecondsPerStep(), 40u);
}

/*!
 * Test that a step takes the time it is made with.
 */
TEST(WanderingSphereTest, StepsEachTimeItIsMadeWith) {
  WanderingSphere const effect{25u};

  EXPECT_EQ(effect.GetMillisecondsPerStep(), 25u);
}

}  // namespace
}  // namespace ledcube
