// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/effect/SortedColumns.h"

#include <gtest/gtest.h>
#include <stdint.h>

#include "ledcube/Frame.h"
#include "ledcube/animation/Animation.h"
#include "test/support/fixtures/unit/ledcube/effect/SortedColumnsFixture.h"
#include "test/support/frames.h"
#include "test/support/stepping.h"

namespace ledcube {
namespace {

/*!
 * Test that SortedColumns has the members a Player calls, of the types
 * Animation.h names, as the compiler checks.
 */
TEST_F(SortedColumnsTest, MeetsTheContractOfAnAnimation) {
  static_assert(internal::IsAnimation<SortedColumns>::value,
                "SortedColumns is an animation a Player can play");
}

/*!
 * Test that it is dark before the first step, which draws the heights, on a
 * frame that was lit.
 */
TEST_F(SortedColumnsTest, IsDarkAtFirst) {
  SortedColumns const effect;
  Frame frame;
  frame.SetVoxels();

  effect.Draw(frame);

  EXPECT_EQ(CountLit(frame), 0u);
}

/*!
 * Test that the first step fills eight columns up to each height, here the
 * least, one between and the greatest, and that they are not sorted yet.
 */
TEST_F(SortedColumnsTest, StartsWithEightColumnsOfEachHeight) {
  SortedColumns effect;
  Frame frame;

  StepBy(effect, 1u);
  effect.Draw(frame);

  EXPECT_EQ(CountLit(frame), 288u);
  EXPECT_EQ(CountColumnsLighting(frame, 1u, 1u), 8u);
  EXPECT_EQ(CountColumnsLighting(frame, 5u, 5u), 8u);
  EXPECT_EQ(CountColumnsLighting(frame, 8u, 8u), 8u);
  EXPECT_NE(CountLitAtY(frame, 0u), 8u);
}

/*!
 * Test that the columns stand still for the first 10 steps and change places
 * from the next on, none of them lost.
 */
TEST_F(SortedColumnsTest, SortsAfterTenStepsOfRest) {
  SortedColumns effect;
  Frame first;
  Frame last;
  Frame sorting;

  StepBy(effect, 1u);
  effect.Draw(first);
  StepBy(effect, 9u);
  effect.Draw(last);
  StepBy(effect, 1u);
  effect.Draw(sorting);

  EXPECT_EQ(CountDiffering(first, last), 0u);
  EXPECT_NE(CountDiffering(last, sorting), 0u);
  EXPECT_EQ(CountLit(sorting), 288u);
}

/*!
 * Test that after the 64 steps that sort them the columns stand as a staircase
 * that rises with y, each row along x a stair of one height.
 */
TEST_F(SortedColumnsTest, EndsAsAStaircase) {
  SortedColumns effect;
  Frame frame;

  StepBy(effect, 74u);
  effect.Draw(frame);

  EXPECT_EQ(CountLit(frame), 288u);
  EXPECT_EQ(CountLitAtY(frame, 0u), 8u);
  EXPECT_EQ(CountLitAtY(frame, 3u), 32u);
  EXPECT_EQ(CountLitAtY(frame, 7u), 64u);
  EXPECT_EQ(frame.GetVoxelsX(0u, 0u), 0xFFu);
  EXPECT_EQ(frame.GetVoxelsX(3u, 3u), 0xFFu);
}

/*!
 * Test that it is done at step 84, after 10 of rest, and that a step more
 * changes nothing.
 */
TEST_F(SortedColumnsTest, IsDoneAfterItsRestAndStaysSo) {
  SortedColumns effect;
  Frame done;
  Frame after;

  StepBy(effect, 83u);
  bool const done_before{effect.IsDone()};
  StepBy(effect, 1u);
  effect.Draw(done);
  StepBy(effect, 1u);
  effect.Draw(after);

  EXPECT_FALSE(done_before);
  EXPECT_TRUE(effect.IsDone());
  EXPECT_EQ(CountDiffering(done, after), 0u);
}

/*!
 * Test that a step takes 60 ms where it is made with no time of its own.
 */
TEST_F(SortedColumnsTest, StepsEach60Milliseconds) {
  SortedColumns const effect;

  EXPECT_EQ(effect.GetMillisecondsPerStep(), 60u);
}

/*!
 * Test that a step takes the time it is made with.
 */
TEST_F(SortedColumnsTest, StepsEachTimeItIsMadeWith) {
  SortedColumns const effect{25u};

  EXPECT_EQ(effect.GetMillisecondsPerStep(), 25u);
}

}  // namespace
}  // namespace ledcube
