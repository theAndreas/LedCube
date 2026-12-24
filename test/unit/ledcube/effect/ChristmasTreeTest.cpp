// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/effect/ChristmasTree.h"

#include <gtest/gtest.h>

#include "ledcube/Frame.h"
#include "ledcube/animation/Animation.h"
#include "test/support/frames.h"
#include "test/support/stepping.h"

namespace ledcube {
namespace {

/*!
 * Test that ChristmasTree has the members a Player calls, of the types
 * Animation.h names, as the compiler checks.
 */
TEST(ChristmasTreeTest, MeetsTheContractOfAnAnimation) {
  static_assert(internal::IsAnimation<ChristmasTree>::kValue,
                "ChristmasTree is an animation a Player can play");
}

/*!
 * Test that at the start the trunk and the star are the four voxels about the
 * axis, and that the layer above the trunk reaches to the walls.
 */
TEST(ChristmasTreeTest, StandsOnATrunkWithAStar) {
  ChristmasTree const effect;
  Frame frame;

  effect.Draw(frame);

  EXPECT_EQ(CountLitInLayer(frame, 0u), 4u);
  EXPECT_EQ(frame.GetVoxel(3u, 3u, 0u), 1u);
  EXPECT_EQ(CountLitInLayer(frame, 7u), 4u);
  EXPECT_EQ(frame.GetVoxel(7u, 4u, 1u), 1u);
  EXPECT_EQ(LitLayers(frame), 0xFFu);
}

/*!
 * Test that it narrows toward the top: at the start a light of layer 1 is at
 * the wall, x 7, one of layer 5 at x 5, and the lights of layer 6 are the four
 * voxels about the axis at most.
 */
TEST(ChristmasTreeTest, NarrowsTowardTheTop) {
  ChristmasTree const effect;
  Frame frame;

  effect.Draw(frame);

  EXPECT_EQ(frame.GetVoxel(7u, 4u, 1u), 1u);
  EXPECT_EQ(frame.GetVoxel(5u, 4u, 5u), 1u);
  EXPECT_EQ(frame.GetVoxel(7u, 4u, 5u), 0u);
  EXPECT_LE(CountLitInLayer(frame, 6u), 4u);
}

/*!
 * Test that it turns: after 4 steps, when the same lights are dark again, the
 * light at x 7 and y 4 of layer 1 has moved on to y 5.
 */
TEST(ChristmasTreeTest, TurnsAboutTheAxis) {
  ChristmasTree effect;
  StepBy(effect, 4u);
  Frame frame;

  effect.Draw(frame);

  EXPECT_EQ(frame.GetVoxel(7u, 5u, 1u), 1u);
  EXPECT_EQ(frame.GetVoxel(7u, 4u, 1u), 0u);
}

/*!
 * Test that of the eight lights above the trunk two are dark, and at the next
 * step others.
 */
TEST(ChristmasTreeTest, DarkensEveryFourthLightByTurns) {
  ChristmasTree effect;
  Frame first;
  Frame second;

  effect.Draw(first);
  effect.Step();
  effect.Draw(second);

  EXPECT_EQ(CountLitInLayer(first, 1u), 6u);
  EXPECT_EQ(CountLitInLayer(second, 1u), 6u);
  EXPECT_GT(CountDiffering(first, second), 0u);
}

/*!
 * Test that the star is dark after 3 steps and lit again after 4.
 */
TEST(ChristmasTreeTest, PutsOutItsStarAtOneStepInFour) {
  ChristmasTree effect;
  Frame dark;
  Frame lit;

  StepBy(effect, 3u);
  effect.Draw(dark);
  effect.Step();
  effect.Draw(lit);

  EXPECT_EQ(CountLitInLayer(dark, 7u), 0u);
  EXPECT_EQ(CountLitInLayer(lit, 7u), 4u);
}

/*!
 * Test that it, which runs on and on, is never done: its end is the Playlist's
 * seconds.
 */
TEST(ChristmasTreeTest, IsNeverDone) {
  static_assert(!ChristmasTree::IsDone(), "it runs on");
  EXPECT_FALSE(ChristmasTree::IsDone());
}

/*!
 * Test that 5 steps in it draws the same on a frame with every voxel lit as on
 * a dark one.
 */
TEST(ChristmasTreeTest, DarkensTheFrameFirst) {
  ChristmasTree effect;
  StepBy(effect, 5u);
  Frame dark;
  Frame lit;
  lit.SetVoxels();

  effect.Draw(dark);
  effect.Draw(lit);

  EXPECT_EQ(CountDiffering(dark, lit), 0u);
}

/*!
 * Test that a step takes 150 ms where it is made with no time of its own.
 */
TEST(ChristmasTreeTest, StepsEach150Milliseconds) {
  ChristmasTree const effect;

  EXPECT_EQ(effect.GetMillisecondsPerStep(), 150u);
}

/*!
 * Test that a step takes the time it is made with.
 */
TEST(ChristmasTreeTest, StepsEachTimeItIsMadeWith) {
  ChristmasTree const effect{25u};

  EXPECT_EQ(effect.GetMillisecondsPerStep(), 25u);
}

}  // namespace
}  // namespace ledcube
