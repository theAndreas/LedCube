// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/effect/DripstoneCave.h"

#include <gtest/gtest.h>
#include <stdint.h>

#include "ledcube/Frame.h"
#include "ledcube/animation/Animation.h"
#include "test/support/fixtures/unit/ledcube/effect/DripstoneCaveFixture.h"
#include "test/support/frames.h"
#include "test/support/stepping.h"

namespace ledcube {
namespace {

/*!
 * Test that DripstoneCave has the members a Player calls, of the types
 * Animation.h names, as the compiler checks.
 */
TEST_F(DripstoneCaveTest, MeetsTheContractOfAnAnimation) {
  static_assert(internal::IsAnimation<DripstoneCave>::value,
                "DripstoneCave is an animation a Player can play");
}

/*!
 * Test that a drop falls from the ceiling at the first place, x 1 and y 1, by a
 * layer each 2 steps, and is on the floor after 18 steps.
 */
TEST_F(DripstoneCaveTest, LetsADropFall) {
  EXPECT_EQ(CountLit(SeenAfter<DripstoneCave>(2u)), 0u);
  EXPECT_EQ(SeenAfter<DripstoneCave>(3u).GetVoxelsZ(1u, 1u), 0x80u);
  EXPECT_EQ(SeenAfter<DripstoneCave>(4u).GetVoxelsZ(1u, 1u), 0x80u);
  EXPECT_EQ(SeenAfter<DripstoneCave>(5u).GetVoxelsZ(1u, 1u), 0x40u);
  EXPECT_EQ(SeenAfter<DripstoneCave>(16u).GetVoxelsZ(1u, 1u), 0x02u);
  EXPECT_EQ(SeenAfter<DripstoneCave>(18u).GetVoxelsZ(1u, 1u), 0x01u);
}

/*!
 * Test that a stone grows by a layer with each drop, from the floor and from
 * the ceiling by turns, 2 x 2 voxels wide with a tip of one, until both meet
 * after 8 drops.
 */
TEST_F(DripstoneCaveTest, GrowsFromBothEnds) {
  EXPECT_EQ(SeenAfter<DripstoneCave>(19u).GetVoxelsZ(1u, 1u), 0x01u);
  EXPECT_EQ(SeenAfter<DripstoneCave>(38u).GetVoxelsZ(1u, 1u), 0x81u);
  EXPECT_EQ(SeenAfter<DripstoneCave>(57u).GetVoxelsZ(1u, 1u), 0x83u);
  EXPECT_EQ(SeenAfter<DripstoneCave>(57u).GetVoxelsZ(2u, 2u), 0x01u);
  EXPECT_EQ(SeenAfter<DripstoneCave>(76u).GetVoxelsZ(1u, 1u), 0xC3u);
  EXPECT_EQ(SeenAfter<DripstoneCave>(76u).GetVoxelsZ(2u, 2u), 0x81u);
  EXPECT_EQ(SeenAfter<DripstoneCave>(133u).GetVoxelsZ(2u, 2u), 0xC7u);
  EXPECT_EQ(SeenAfter<DripstoneCave>(152u).GetVoxelsZ(2u, 2u), 0xFFu);
}

/*!
 * Test that the columns stand at four places and are done one after another,
 * those with more steps between their drops later, after 19, 22, 25 and 28
 * steps for each of 8; the last drop closes the gap 2 steps before.
 */
TEST_F(DripstoneCaveTest, MakesFourColumns) {
  EXPECT_EQ(CountColumns(SeenAfter<DripstoneCave>(149u)), 0u);
  EXPECT_EQ(CountColumns(SeenAfter<DripstoneCave>(150u)), 1u);
  EXPECT_EQ(CountColumns(SeenAfter<DripstoneCave>(152u)), 4u);
  EXPECT_EQ(CountColumns(SeenAfter<DripstoneCave>(176u)), 8u);
  EXPECT_EQ(CountColumns(SeenAfter<DripstoneCave>(200u)), 12u);
  EXPECT_EQ(CountColumns(SeenAfter<DripstoneCave>(221u)), 12u);
  Frame const done{SeenAfter<DripstoneCave>(224u)};
  EXPECT_EQ(CountColumns(done), 16u);
  EXPECT_NE(done.GetVoxel(2u, 2u, 0u), 0u);
  EXPECT_NE(done.GetVoxel(6u, 1u, 0u), 0u);
  EXPECT_NE(done.GetVoxel(7u, 6u, 0u), 0u);
  EXPECT_NE(done.GetVoxel(2u, 6u, 0u), 0u);
}

/*!
 * Test that the columns stay until step 232 and are washed away from the top, a
 * layer each 3 steps, and that the round begins anew after 256.
 */
TEST_F(DripstoneCaveTest, WashesTheColumnsAway) {
  EXPECT_EQ(LitLayers(SeenAfter<DripstoneCave>(234u)), 0xFFu);
  EXPECT_EQ(LitLayers(SeenAfter<DripstoneCave>(235u)), 0x7Fu);
  EXPECT_EQ(LitLayers(SeenAfter<DripstoneCave>(253u)), 0x01u);
  EXPECT_EQ(CountLit(SeenAfter<DripstoneCave>(256u)), 0u);
  EXPECT_EQ(CountDiffering(SeenAfter<DripstoneCave>(294u),
                           SeenAfter<DripstoneCave>(38u)),
            0u);
}

/*!
 * Test that it is not done after 1000 steps: it runs on and on.
 */
TEST_F(DripstoneCaveTest, IsNeverDone) {
  DripstoneCave effect;

  StepBy(effect, 1000u);

  EXPECT_FALSE(effect.IsDone());
}

/*!
 * Test that 60 steps in it draws the same on a frame with every voxel lit as on
 * a dark one.
 */
TEST_F(DripstoneCaveTest, DarkensWhatTheFrameHeld) {
  DripstoneCave effect;
  StepBy(effect, 60u);
  Frame dark;
  Frame lit;
  lit.SetVoxels();

  effect.Draw(dark);
  effect.Draw(lit);

  EXPECT_NE(CountLit(dark), 0u);
  EXPECT_EQ(CountDiffering(dark, lit), 0u);
}

/*!
 * Test that a step takes 60 ms where it is made with no time of its own.
 */
TEST_F(DripstoneCaveTest, StepsEach60Milliseconds) {
  DripstoneCave const effect;

  EXPECT_EQ(effect.GetMillisecondsPerStep(), 60u);
}

/*!
 * Test that a step takes the time it is made with.
 */
TEST_F(DripstoneCaveTest, StepsEachTimeItIsMadeWith) {
  DripstoneCave const effect{25u};

  EXPECT_EQ(effect.GetMillisecondsPerStep(), 25u);
}

}  // namespace
}  // namespace ledcube
