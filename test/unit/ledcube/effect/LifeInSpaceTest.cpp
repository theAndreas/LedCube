// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/effect/LifeInSpace.h"

#include <gtest/gtest.h>
#include <stdint.h>

#include "ledcube/Frame.h"
#include "ledcube/animation/Animation.h"
#include "test/support/fixtures/unit/ledcube/effect/LifeInSpaceFixture.h"
#include "test/support/frames.h"
#include "test/support/stepping.h"

namespace ledcube {
namespace {

/*!
 * Test that LifeInSpace has the members a Player calls, of the types
 * Animation.h names, as the compiler checks.
 */
TEST_F(LifeInSpaceTest, MeetsTheContractOfAnAnimation) {
  static_assert(internal::IsAnimation<LifeInSpace>::value,
                "LifeInSpace is an animation a Player can play");
}

/*!
 * Test that a cell has 26 neighbours where all live, in the middle and in a
 * corner, whose neighbours wrap around the faces, and is not its own.
 */
TEST_F(LifeInSpaceTest, CountsThe26Around) {
  Frame full;
  full.SetVoxels();
  Frame alone;
  alone.SetVoxel(7u, 7u, 7u);

  EXPECT_EQ(internal::NeighboursOfRow(full, Voxel{0u, 4u, 5u})[3u], 26u);
  EXPECT_EQ(internal::NeighboursOfRow(full, Voxel{0u, 0u, 0u})[0u], 26u);
  EXPECT_EQ(internal::NeighboursOfRow(alone, Voxel{0u, 7u, 7u})[7u], 0u);
  EXPECT_EQ(internal::NeighboursOfRow(alone, Voxel{0u, 0u, 0u})[0u], 1u);
}

/*!
 * Test that a dead cell is born with 5 living neighbours, and with neither 4
 * nor 6.
 */
TEST_F(LifeInSpaceTest, IsBornWithFive) {
  EXPECT_FALSE(MiddleLivesNext(false, 4u));
  EXPECT_TRUE(MiddleLivesNext(false, 5u));
  EXPECT_FALSE(MiddleLivesNext(false, 6u));
}

/*!
 * Test that a living cell lives on with 4 or 5 living neighbours, and dies with
 * 3, 6 and all 26.
 */
TEST_F(LifeInSpaceTest, LivesOnWithFourOrFive) {
  EXPECT_FALSE(MiddleLivesNext(true, 3u));
  EXPECT_TRUE(MiddleLivesNext(true, 4u));
  EXPECT_TRUE(MiddleLivesNext(true, 5u));
  EXPECT_FALSE(MiddleLivesNext(true, 6u));
  EXPECT_FALSE(MiddleLivesNext(true, 26u));
}

/*!
 * Test that two generations are the same only where every cell is.
 */
TEST_F(LifeInSpaceTest, TellsGenerationsApart) {
  Frame one;
  one.SetVoxel(7u, 7u, 7u);
  Frame const same{one};

  EXPECT_TRUE(internal::IsSame(one, same));
  EXPECT_FALSE(internal::IsSame(one, Frame{}));
}

/*!
 * Test that the cube is dark before the first step, which gives life to about
 * 3 cells in 16, 96 of 512.
 */
TEST_F(LifeInSpaceTest, StartsWithAGenerationOfChance) {
  LifeInSpace effect;
  Frame before;
  before.SetVoxels();
  Frame first;

  effect.Draw(before);
  effect.Step();
  effect.Draw(first);

  EXPECT_EQ(CountLit(before), 0u);
  EXPECT_GT(CountLit(first), 60u);
  EXPECT_LT(CountLit(first), 132u);
}

/*!
 * Test that a generation follows from the one before by the rule.
 */
TEST_F(LifeInSpaceTest, FollowsTheRule) {
  LifeInSpace effect;
  Frame first;
  Frame second;

  effect.Step();
  effect.Draw(first);
  effect.Step();
  effect.Draw(second);

  EXPECT_EQ(CountDiffering(second, internal::NextInSpace(first)), 0u);
}

/*!
 * Test that over 5000 steps life starts anew again and again, and at the
 * latest after 60 generations, where it neither dies out nor stands still.
 */
TEST_F(LifeInSpaceTest, StartsAnewAfterSixtyGenerationsAtMost) {
  LifeInSpace effect;

  Lived const lived{Watched(effect, 5000u)};

  EXPECT_GT(lived.anew, 80u);
  EXPECT_EQ(lived.longest, 60u);
}

/*!
 * Test that 5 steps in it draws the same on a frame with every voxel lit as on
 * a dark one.
 */
TEST_F(LifeInSpaceTest, DarkensWhatTheFrameHeld) {
  LifeInSpace effect;
  StepBy(effect, 5u);
  Frame dark;
  Frame lit;
  lit.SetVoxels();

  effect.Draw(dark);
  effect.Draw(lit);

  EXPECT_NE(CountLit(dark), 0u);
  EXPECT_EQ(CountDiffering(dark, lit), 0u);
}

/*!
 * Test that it, which runs on and on, is never done: its end is the Playlist's
 * seconds.
 */
TEST_F(LifeInSpaceTest, IsNeverDone) {
  static_assert(!LifeInSpace::IsDone(), "it runs on");
  EXPECT_FALSE(LifeInSpace::IsDone());
}

/*!
 * Test that a step takes 200 ms where it is made with no time of its own.
 */
TEST_F(LifeInSpaceTest, StepsEach200Milliseconds) {
  LifeInSpace const effect;

  EXPECT_EQ(effect.GetMillisecondsPerStep(), 200u);
}

/*!
 * Test that a step takes the time it is made with.
 */
TEST_F(LifeInSpaceTest, StepsEachTimeItIsMadeWith) {
  LifeInSpace const effect{25u};

  EXPECT_EQ(effect.GetMillisecondsPerStep(), 25u);
}

}  // namespace
}  // namespace ledcube
