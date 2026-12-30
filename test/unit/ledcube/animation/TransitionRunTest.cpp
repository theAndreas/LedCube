// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/animation/TransitionRun.h"

#include <gtest/gtest.h>
#include <stdint.h>

#include "ledcube/Frame.h"
#include "ledcube/animation/Transition.h"
#include "test/support/fixtures/unit/ledcube/animation/TransitionRunFixture.h"
#include "test/support/frames.h"

namespace ledcube::internal {
namespace {

/*!
 * Test that a cut of 1 s runs not at all, though it has a time.
 */
TEST(TransitionRunTest, DoesNotRunForACut) {
  TransitionRun run;

  run.Start(kStart, Transition::kCut, kOneSecond);

  EXPECT_FALSE(run.IsRunning());
}

/*!
 * Test that a dissolve of 0 tenths, which takes no time and so is a cut, does
 * not run.
 */
TEST(TransitionRunTest, DoesNotRunForNoTime) {
  TransitionRun run;

  run.Start(kStart, Transition::kDissolve, 0u);

  EXPECT_FALSE(run.IsRunning());
}

/*!
 * Test that a dissolve of 1 s, a transition that has a time, runs once started.
 */
TEST(TransitionRunTest, RunsOnceStarted) {
  TransitionRun run;

  run.Start(kStart, Transition::kDissolve, kOneSecond);

  EXPECT_TRUE(run.IsRunning());
}

/*!
 * Test that an Apply() at the time of Start() has reached no voxel yet.
 */
TEST(TransitionRunTest, DissolvesNothingAtItsStart) {
  TransitionRun run;
  run.Start(kStart, Transition::kDissolve, kOneSecond);
  Frame frame;

  run.Apply(frame, AllLit(), kStart);

  EXPECT_EQ(CountLit(frame), 0u);
}

/*!
 * Test that an Apply() after 500 of 1000 ms reaches 256 of the 512 voxels.
 */
TEST(TransitionRunTest, DissolvesHalfTheVoxelsHalfwayThrough) {
  TransitionRun run;
  run.Start(kStart, Transition::kDissolve, kOneSecond);
  Frame frame;

  run.Apply(frame, AllLit(), kStart + 500u);

  EXPECT_EQ(CountLit(frame), 256u);
}

/*!
 * Test that a dissolve applied in three parts ends with every voxel lit.
 *
 * - Apply() at 300 and at 700 ms takes over the voxels reached by then.
 * - Apply() at its end, 1000 ms, takes over the rest: all 512.
 */
TEST(TransitionRunTest, DissolvesEveryVoxelOnceAtItsEnd) {
  TransitionRun run;
  run.Start(kStart, Transition::kDissolve, kOneSecond);
  Frame frame;
  run.Apply(frame, AllLit(), kStart + 300u);
  run.Apply(frame, AllLit(), kStart + 700u);

  run.Apply(frame, AllLit(), kStart + 1000u);

  EXPECT_EQ(CountLit(frame), 512u);
}

/*!
 * Test that a voxel taken over once is not taken over again: what the frame
 * holds there by then stays.
 *
 * - Apply() halfway takes over 256 voxels, which are then cleared.
 * - Apply() at its end takes over the other 256 alone.
 */
TEST(TransitionRunTest, TakesEachVoxelOverOnce) {
  TransitionRun run;
  run.Start(kStart, Transition::kDissolve, kOneSecond);
  Frame frame;
  run.Apply(frame, AllLit(), kStart + 500u);
  frame.ClearVoxels();

  run.Apply(frame, AllLit(), kStart + 1000u);

  EXPECT_EQ(CountLit(frame), 256u);
}

/*!
 * Test that after an Apply() at its end the dissolve runs no more.
 */
TEST(TransitionRunTest, EndsOnceItTookEveryVoxelOver) {
  TransitionRun run;
  run.Start(kStart, Transition::kDissolve, kOneSecond);
  Frame frame;

  run.Apply(frame, AllLit(), kStart + 1000u);

  EXPECT_FALSE(run.IsRunning());
}

/*!
 * Test that after a quarter of a dissolve into a dark picture the 384 voxels it
 * has not reached keep the picture before.
 */
TEST(TransitionRunTest, KeepsTheVoxelsItHasNotReached) {
  TransitionRun run;
  run.Start(kStart, Transition::kDissolve, kOneSecond);
  Frame frame;
  frame.SetVoxels();

  run.Apply(frame, Frame{}, kStart + 250u);

  EXPECT_EQ(CountLit(frame), 384u);
}

/*!
 * Test that a start 500 ms before the clock overflows and an Apply() 500 ms
 * after make a whole second, counted as a difference, and take over all 512
 * voxels.
 */
TEST(TransitionRunTest, CountsItsTimeAcrossTheClocksOverflow) {
  TransitionRun run;
  run.Start(0xFFFFFE0Cu, Transition::kDissolve, kOneSecond);
  Frame frame;

  run.Apply(frame, AllLit(), 0x000001F4u);

  EXPECT_EQ(CountLit(frame), 512u);
}

/*!
 * Test that a wipe down of 0.8 s, a plane each 0.1 s, takes over z 7 with its
 * first plane.
 */
TEST(TransitionRunTest, WipesTheTopLayerFirstDown) {
  TransitionRun run;
  run.Start(kStart, Transition::kWipeDown, 8u);
  Frame frame;

  run.Apply(frame, AllLit(), kStart + 100u);

  EXPECT_EQ(frame.GetVoxelsZ(4, 4), 0x80u);
}

/*!
 * Test that a wipe up takes over z 0 with its first plane, of 0.1 s.
 */
TEST(TransitionRunTest, WipesTheBottomLayerFirstUp) {
  TransitionRun run;
  run.Start(kStart, Transition::kWipeUp, 8u);
  Frame frame;

  run.Apply(frame, AllLit(), kStart + 100u);

  EXPECT_EQ(frame.GetVoxelsZ(4, 4), 0x01u);
}

/*!
 * Test that a wipe along x takes over x 0 with its first plane, of 0.1 s.
 */
TEST(TransitionRunTest, WipesThePlaneAtXZeroFirstAlongX) {
  TransitionRun run;
  run.Start(kStart, Transition::kWipeAlongX, 8u);
  Frame frame;

  run.Apply(frame, AllLit(), kStart + 100u);

  EXPECT_EQ(frame.GetVoxelsX(4, 4), 0x01u);
}

/*!
 * Test that a wipe along y takes over y 0 with its first plane, of 0.1 s.
 */
TEST(TransitionRunTest, WipesThePlaneAtYZeroFirstAlongY) {
  TransitionRun run;
  run.Start(kStart, Transition::kWipeAlongY, 8u);
  Frame frame;

  run.Apply(frame, AllLit(), kStart + 100u);

  EXPECT_EQ(frame.GetVoxelsY(4, 4), 0x01u);
}

/*!
 * Test that a wipe down at its end, 0.8 s, has taken over all 8 planes.
 */
TEST(TransitionRunTest, WipesEveryPlaneAtItsEnd) {
  TransitionRun run;
  run.Start(kStart, Transition::kWipeDown, 8u);
  Frame frame;

  run.Apply(frame, AllLit(), kStart + 800u);

  EXPECT_EQ(CountLit(frame), 512u);
}

/*!
 * Test that a value cast from a number, 99, which names no transition, is taken
 * as a cut and does not run.
 */
TEST(TransitionRunTest, DoesNotRunForATransitionNoEnumeratorNames) {
  TransitionRun run;

  run.Start(kStart, static_cast<Transition>(99u), kOneSecond);

  EXPECT_FALSE(run.IsRunning());
}

/*!
 * Test that the first two voxels a dissolve takes over, at 4 ms, are those of
 * the LFSR's order from 1: 1, at x 1, then 272, at x 0, y 2 and z 4.
 */
TEST(TransitionRunTest, DissolvesTheVoxelsInTheLfsrsOrder) {
  TransitionRun run;
  run.Start(kStart, Transition::kDissolve, kOneSecond);
  Frame frame;

  run.Apply(frame, AllLit(), kStart + 4u);

  EXPECT_EQ(CountLit(frame), 2u);
  EXPECT_EQ(frame.GetVoxel(1, 0, 0), 1u);
  EXPECT_EQ(frame.GetVoxel(0, 2, 4), 1u);
}

/*!
 * Test that 1 ms before its end a dissolve has taken over 511 voxels, all but
 * the voxel 0, which the LFSR never gives and the order leaves for last.
 */
TEST(TransitionRunTest, DissolvesTheVoxelZeroLast) {
  TransitionRun run;
  run.Start(kStart, Transition::kDissolve, kOneSecond);
  Frame frame;

  run.Apply(frame, AllLit(), kStart + 999u);

  EXPECT_EQ(CountLit(frame), 511u);
  EXPECT_EQ(frame.GetVoxel(0, 0, 0), 0u);
}

/*!
 * Test that a dissolve of 0.1 s, the shortest, has taken over half the voxels
 * after 50 ms.
 */
TEST(TransitionRunTest, DissolvesInTheShortestTimeHalfInHalfOfIt) {
  TransitionRun run;
  run.Start(kStart, Transition::kDissolve, 1u);
  Frame frame;

  run.Apply(frame, AllLit(), kStart + 50u);

  EXPECT_EQ(CountLit(frame), 256u);
}

/*!
 * Test that a dissolve of 25.5 s, the longest, whose 512 voxels times its 25500
 * ms overflow 16 bits, takes over its last voxel at its end.
 *
 * - 1 ms before its end, 511 voxels are taken over.
 * - At its end, the last one is.
 */
TEST(TransitionRunTest, DissolvesInTheLongestTimeTheLastVoxelAtItsEnd) {
  TransitionRun run;
  run.Start(kStart, Transition::kDissolve, 255u);
  Frame frame;
  run.Apply(frame, AllLit(), kStart + 25499u);
  ASSERT_EQ(CountLit(frame), 511u);

  run.Apply(frame, AllLit(), kStart + 25500u);

  EXPECT_EQ(CountLit(frame), 512u);
}

/*!
 * Test that a wipe down after its second plane, 0.2 s, has taken over z 7, then
 * z 6.
 */
TEST(TransitionRunTest, WipesDownTheLayerBelowNext) {
  TransitionRun run;
  run.Start(kStart, Transition::kWipeDown, 8u);
  Frame frame;

  run.Apply(frame, AllLit(), kStart + 200u);

  EXPECT_EQ(frame.GetVoxelsZ(4, 4), 0xC0u);
}

/*!
 * Test that a wipe up after its second plane, 0.2 s, has taken over z 0, then z
 * 1.
 */
TEST(TransitionRunTest, WipesUpTheLayerAboveNext) {
  TransitionRun run;
  run.Start(kStart, Transition::kWipeUp, 8u);
  Frame frame;

  run.Apply(frame, AllLit(), kStart + 200u);

  EXPECT_EQ(frame.GetVoxelsZ(4, 4), 0x03u);
}

/*!
 * Test that a wipe along x after its second plane, 0.2 s, has taken over x 0,
 * then x 1.
 */
TEST(TransitionRunTest, WipesAlongXThePlaneAtXOneNext) {
  TransitionRun run;
  run.Start(kStart, Transition::kWipeAlongX, 8u);
  Frame frame;

  run.Apply(frame, AllLit(), kStart + 200u);

  EXPECT_EQ(frame.GetVoxelsX(4, 4), 0x03u);
}

/*!
 * Test that a wipe along y after its second plane, 0.2 s, has taken over y 0,
 * then y 1.
 */
TEST(TransitionRunTest, WipesAlongYThePlaneAtYOneNext) {
  TransitionRun run;
  run.Start(kStart, Transition::kWipeAlongY, 8u);
  Frame frame;

  run.Apply(frame, AllLit(), kStart + 200u);

  EXPECT_EQ(frame.GetVoxelsY(4, 4), 0x03u);
}

/*!
 * Test that a dissolve started again halfway through takes over from the LFSR's
 * first voxel again, not from where it was.
 *
 * - Apply() at 500 ms, then Start() again at 500 ms.
 * - Apply() 4 ms later takes over the voxels 1 and 272, as at a first start.
 */
TEST(TransitionRunTest, DissolvesFromItsFirstVoxelWhenStartedAgain) {
  TransitionRun run;
  run.Start(kStart, Transition::kDissolve, kOneSecond);
  Frame before;
  run.Apply(before, AllLit(), kStart + 500u);
  run.Start(kStart + 500u, Transition::kDissolve, kOneSecond);
  Frame frame;

  run.Apply(frame, AllLit(), kStart + 504u);

  EXPECT_EQ(CountLit(frame), 2u);
  EXPECT_EQ(frame.GetVoxel(1, 0, 0), 1u);
  EXPECT_EQ(frame.GetVoxel(0, 2, 4), 1u);
}

/*!
 * Test that a wipe aslant of 2.2 s, a plane each 0.1 s, takes over the corner
 * at 0, 0, 0 and the 3 voxels beside it with its first two planes.
 */
TEST(TransitionRunTest, WipesAslantFromTheCornerAtZero) {
  TransitionRun run;
  run.Start(kStart, Transition::kWipeAslant, 22u);
  Frame frame;

  run.Apply(frame, AllLit(), kStart + 200u);

  EXPECT_EQ(CountLit(frame), 4u);
  EXPECT_EQ(frame.GetVoxel(0, 0, 0), 1u);
  EXPECT_EQ(frame.GetVoxel(1, 0, 0), 1u);
  EXPECT_EQ(frame.GetVoxel(0, 1, 0), 1u);
  EXPECT_EQ(frame.GetVoxel(0, 0, 1), 1u);
}

/*!
 * Test that a ball that grows in 1.2 s, a shell each 0.1 s, takes over the 8
 * voxels about the center with its first shell.
 */
TEST(TransitionRunTest, GrowsFromTheCenter) {
  TransitionRun run;
  run.Start(kStart, Transition::kGrow, 12u);
  Frame frame;

  run.Apply(frame, AllLit(), kStart + 100u);

  EXPECT_EQ(CountLit(frame), 8u);
  EXPECT_EQ(frame.GetVoxel(3, 3, 3), 1u);
  EXPECT_EQ(frame.GetVoxel(4, 4, 4), 1u);
}

/*!
 * Test that what shrinks in 1.2 s, a shell each 0.1 s, takes over the 8 corners
 * with its first shell.
 */
TEST(TransitionRunTest, ShrinksFromTheCorners) {
  TransitionRun run;
  run.Start(kStart, Transition::kShrink, 12u);
  Frame frame;

  run.Apply(frame, AllLit(), kStart + 100u);

  EXPECT_EQ(CountLit(frame), 8u);
  EXPECT_EQ(frame.GetVoxel(0, 0, 0), 1u);
  EXPECT_EQ(frame.GetVoxel(7, 7, 7), 1u);
}

/*!
 * Test that a hand that sweeps in 3.2 s, a sector each 0.1 s, has taken over
 * the quarter at x and y 4 to 7 after its first 8 sectors: 128 voxels.
 */
TEST(TransitionRunTest, SweepsTheFirstQuarterInAQuarterOfItsTime) {
  TransitionRun run;
  run.Start(kStart, Transition::kSweep, 32u);
  Frame frame;

  run.Apply(frame, AllLit(), kStart + 800u);

  EXPECT_EQ(CountLit(frame), 128u);
  EXPECT_EQ(frame.GetVoxel(4, 4, 0), 1u);
  EXPECT_EQ(frame.GetVoxel(7, 7, 7), 1u);
}

/*!
 * Test that a transition in blocks of 6.4 s, a block each 0.1 s, takes over the
 * 8 voxels of the block at 0, 0, 0 with its first.
 */
TEST(TransitionRunTest, TakesOverABlockAtOnce) {
  TransitionRun run;
  run.Start(kStart, Transition::kBlocks, 64u);
  Frame frame;

  run.Apply(frame, AllLit(), kStart + 100u);

  EXPECT_EQ(CountLit(frame), 8u);
  EXPECT_EQ(frame.GetVoxel(0, 0, 0), 1u);
  EXPECT_EQ(frame.GetVoxel(1, 1, 1), 1u);
}

/*!
 * Test that what pours in 1.8 s, a layer each 0.1 s, takes over with its first
 * the top voxels of the 6 columns that start at once.
 */
TEST(TransitionRunTest, PoursFromTheTopOfTheFirstColumns) {
  TransitionRun run;
  run.Start(kStart, Transition::kPour, 18u);
  Frame frame;

  run.Apply(frame, AllLit(), kStart + 100u);

  EXPECT_EQ(CountLit(frame), 6u);
  EXPECT_EQ(frame.GetVoxel(0, 0, 7), 1u);
  EXPECT_EQ(frame.GetVoxel(4, 5, 7), 1u);
}

/*!
 * Test that what pours down takes no voxel over twice.
 *
 * - Apply() at 900 of 1800 ms, halfway, whose voxels are then cleared.
 * - Apply() at its end takes over the rest: nothing of the column at 0, 0,
 *   which had come down by then, and all of that at 2, 0, which had yet to
 *   start.
 */
TEST(TransitionRunTest, TakesNoVoxelPouredOverTwice) {
  TransitionRun run;
  run.Start(kStart, Transition::kPour, 18u);
  Frame frame;
  run.Apply(frame, AllLit(), kStart + 900u);
  frame.ClearVoxels();

  run.Apply(frame, AllLit(), kStart + 1800u);

  EXPECT_EQ(frame.GetVoxelsZ(0, 0), 0x00u);
  EXPECT_EQ(frame.GetVoxelsZ(2, 0), 0xFFu);
}

/*!
 * Test that a sweep at its end, 0.8 s, has taken over every voxel, and runs no
 * more.
 */
TEST(TransitionRunTest, SweepsEveryVoxelAtItsEnd) {
  TransitionRun run;
  run.Start(kStart, Transition::kSweep, 8u);
  Frame frame;

  run.Apply(frame, AllLit(), kStart + 800u);

  EXPECT_EQ(CountLit(frame), 512u);
  EXPECT_FALSE(run.IsRunning());
}

}  // namespace
}  // namespace ledcube::internal
