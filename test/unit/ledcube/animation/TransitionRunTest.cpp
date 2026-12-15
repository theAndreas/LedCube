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

// Tests a cut of 1 s, which runs not at all, though it has a time.
TEST(TransitionRunTest, DoesNotRunForACut) {
  TransitionRun run;

  run.Start(kStart, Transition::kCut, kOneSecond);

  EXPECT_FALSE(run.IsRunning());
}

// Tests a dissolve of 0 tenths, which takes no time and so is a cut.
TEST(TransitionRunTest, DoesNotRunForNoTime) {
  TransitionRun run;

  run.Start(kStart, Transition::kDissolve, 0u);

  EXPECT_FALSE(run.IsRunning());
}

// Tests a dissolve of 1 s, a transition that has a time.
TEST(TransitionRunTest, RunsOnceStarted) {
  TransitionRun run;

  run.Start(kStart, Transition::kDissolve, kOneSecond);

  EXPECT_TRUE(run.IsRunning());
}

// Tests an Apply() at the time of Start(), which has reached no voxel yet.
TEST(TransitionRunTest, DissolvesNothingAtItsStart) {
  TransitionRun run;
  run.Start(kStart, Transition::kDissolve, kOneSecond);
  Frame frame;

  run.Apply(frame, AllLit(), kStart);

  EXPECT_EQ(CountLit(frame), 0u);
}

// Tests an Apply() after 500 of 1000 ms, which reaches 256 of the 512
// voxels.
TEST(TransitionRunTest, DissolvesHalfTheVoxelsHalfwayThrough) {
  TransitionRun run;
  run.Start(kStart, Transition::kDissolve, kOneSecond);
  Frame frame;

  run.Apply(frame, AllLit(), kStart + 500u);

  EXPECT_EQ(CountLit(frame), 256u);
}

/*
 * Tests a dissolve applied in three parts, which ends with every voxel lit.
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

/*
 * Tests that a voxel taken over once is not taken over again: what the frame
 * holds there by then stays.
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

// Tests an Apply() at its end, after which it runs no more.
TEST(TransitionRunTest, EndsOnceItTookEveryVoxelOver) {
  TransitionRun run;
  run.Start(kStart, Transition::kDissolve, kOneSecond);
  Frame frame;

  run.Apply(frame, AllLit(), kStart + 1000u);

  EXPECT_FALSE(run.IsRunning());
}

// Tests a quarter of a dissolve into a dark picture: the 384 voxels it has
// not reached keep the picture before.
TEST(TransitionRunTest, KeepsTheVoxelsItHasNotReached) {
  TransitionRun run;
  run.Start(kStart, Transition::kDissolve, kOneSecond);
  Frame frame;
  frame.SetVoxels();

  run.Apply(frame, Frame{}, kStart + 250u);

  EXPECT_EQ(CountLit(frame), 384u);
}

// Tests a start 500 ms before the clock overflows and an Apply() 500 ms
// after: a whole second, counted as a difference.
TEST(TransitionRunTest, CountsItsTimeAcrossTheClocksOverflow) {
  TransitionRun run;
  run.Start(0xFFFFFE0Cu, Transition::kDissolve, kOneSecond);
  Frame frame;

  run.Apply(frame, AllLit(), 0x000001F4u);

  EXPECT_EQ(CountLit(frame), 512u);
}

// Tests a wipe down of 0.8 s, a plane each 0.1 s, after its first plane:
// z 7.
TEST(TransitionRunTest, WipesTheTopLayerFirstDown) {
  TransitionRun run;
  run.Start(kStart, Transition::kWipeDown, 8u);
  Frame frame;

  run.Apply(frame, AllLit(), kStart + 100u);

  EXPECT_EQ(frame.GetVoxelsZFast(4, 4), 0x80u);
}

// Tests a wipe up after its first plane of 0.1 s: z 0.
TEST(TransitionRunTest, WipesTheBottomLayerFirstUp) {
  TransitionRun run;
  run.Start(kStart, Transition::kWipeUp, 8u);
  Frame frame;

  run.Apply(frame, AllLit(), kStart + 100u);

  EXPECT_EQ(frame.GetVoxelsZFast(4, 4), 0x01u);
}

// Tests a wipe along x after its first plane of 0.1 s: x 0.
TEST(TransitionRunTest, WipesThePlaneAtXZeroFirstAlongX) {
  TransitionRun run;
  run.Start(kStart, Transition::kWipeAlongX, 8u);
  Frame frame;

  run.Apply(frame, AllLit(), kStart + 100u);

  EXPECT_EQ(frame.GetVoxelsXFast(4, 4), 0x01u);
}

// Tests a wipe along y after its first plane of 0.1 s: y 0.
TEST(TransitionRunTest, WipesThePlaneAtYZeroFirstAlongY) {
  TransitionRun run;
  run.Start(kStart, Transition::kWipeAlongY, 8u);
  Frame frame;

  run.Apply(frame, AllLit(), kStart + 100u);

  EXPECT_EQ(frame.GetVoxelsYFast(4, 4), 0x01u);
}

// Tests a wipe down at its end, 0.8 s, with all 8 planes taken over.
TEST(TransitionRunTest, WipesEveryPlaneAtItsEnd) {
  TransitionRun run;
  run.Start(kStart, Transition::kWipeDown, 8u);
  Frame frame;

  run.Apply(frame, AllLit(), kStart + 800u);

  EXPECT_EQ(CountLit(frame), 512u);
}

// Tests a value cast from a number, 99, which names no transition and is
// taken as a cut.
TEST(TransitionRunTest, DoesNotRunForATransitionNoEnumeratorNames) {
  TransitionRun run;

  run.Start(kStart, static_cast<Transition>(99u), kOneSecond);

  EXPECT_FALSE(run.IsRunning());
}

// Tests the first two voxels, at 4 ms: the LFSR's order from 1 takes 1, at
// x 1, then 272, at x 0, y 2 and z 4.
TEST(TransitionRunTest, DissolvesTheVoxelsInTheLfsrsOrder) {
  TransitionRun run;
  run.Start(kStart, Transition::kDissolve, kOneSecond);
  Frame frame;

  run.Apply(frame, AllLit(), kStart + 4u);

  EXPECT_EQ(CountLit(frame), 2u);
  EXPECT_EQ(frame.GetVoxelFast(1, 0, 0), 1u);
  EXPECT_EQ(frame.GetVoxelFast(0, 2, 4), 1u);
}

// Tests 1 ms before its end: 511 voxels taken over, all but the voxel 0,
// which the LFSR never gives and the order leaves for last.
TEST(TransitionRunTest, DissolvesTheVoxelZeroLast) {
  TransitionRun run;
  run.Start(kStart, Transition::kDissolve, kOneSecond);
  Frame frame;

  run.Apply(frame, AllLit(), kStart + 999u);

  EXPECT_EQ(CountLit(frame), 511u);
  EXPECT_EQ(frame.GetVoxelFast(0, 0, 0), 0u);
}

// Tests a dissolve of 0.1 s, the shortest, after 50 ms: half the voxels.
TEST(TransitionRunTest, DissolvesInTheShortestTimeHalfInHalfOfIt) {
  TransitionRun run;
  run.Start(kStart, Transition::kDissolve, 1u);
  Frame frame;

  run.Apply(frame, AllLit(), kStart + 50u);

  EXPECT_EQ(CountLit(frame), 256u);
}

/*
 * Tests a dissolve of 25.5 s, the longest, whose 512 voxels times its
 * 25500 ms overflow 16 bits.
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

// Tests a wipe down after its second plane, 0.2 s: z 7, then z 6.
TEST(TransitionRunTest, WipesDownTheLayerBelowNext) {
  TransitionRun run;
  run.Start(kStart, Transition::kWipeDown, 8u);
  Frame frame;

  run.Apply(frame, AllLit(), kStart + 200u);

  EXPECT_EQ(frame.GetVoxelsZFast(4, 4), 0xC0u);
}

// Tests a wipe up after its second plane, 0.2 s: z 0, then z 1.
TEST(TransitionRunTest, WipesUpTheLayerAboveNext) {
  TransitionRun run;
  run.Start(kStart, Transition::kWipeUp, 8u);
  Frame frame;

  run.Apply(frame, AllLit(), kStart + 200u);

  EXPECT_EQ(frame.GetVoxelsZFast(4, 4), 0x03u);
}

// Tests a wipe along x after its second plane, 0.2 s: x 0, then x 1.
TEST(TransitionRunTest, WipesAlongXThePlaneAtXOneNext) {
  TransitionRun run;
  run.Start(kStart, Transition::kWipeAlongX, 8u);
  Frame frame;

  run.Apply(frame, AllLit(), kStart + 200u);

  EXPECT_EQ(frame.GetVoxelsXFast(4, 4), 0x03u);
}

// Tests a wipe along y after its second plane, 0.2 s: y 0, then y 1.
TEST(TransitionRunTest, WipesAlongYThePlaneAtYOneNext) {
  TransitionRun run;
  run.Start(kStart, Transition::kWipeAlongY, 8u);
  Frame frame;

  run.Apply(frame, AllLit(), kStart + 200u);

  EXPECT_EQ(frame.GetVoxelsYFast(4, 4), 0x03u);
}

/*
 * Tests a dissolve started again halfway through, which takes over from the
 * LFSR's first voxel again, not from where it was.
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
  EXPECT_EQ(frame.GetVoxelFast(1, 0, 0), 1u);
  EXPECT_EQ(frame.GetVoxelFast(0, 2, 4), 1u);
}

}  // namespace
}  // namespace ledcube::internal
