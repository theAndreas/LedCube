// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/effect/BitPatterns.h"

#include <gtest/gtest.h>
#include <stdint.h>

#include "ledcube/Frame.h"
#include "ledcube/animation/Animation.h"
#include "test/support/fixtures/unit/ledcube/effect/BitPatternsFixture.h"
#include "test/support/frames.h"

namespace ledcube {
namespace {

/*!
 * Test that it has, where the compiler checks it, the members a Player calls,
 * of the types Animation.h names.
 */
TEST(BitPatternsTest, MeetsTheContractOfAnAnimation) {
  static_assert(internal::IsAnimation<BitPatterns>::kValue,
                "BitPatterns is an animation a Player can play");
}

/*!
 * Test that it starts with the bands of x ^ y ^ z, lit where its bit 2 is,
 * on a frame whose voxels it all writes.
 *
 * - Half the voxels are lit.
 * - The voxel at 4, 0, 0 and at 1, 2, 4, of 4 and 7, are lit.
 * - The voxel at 0, 0, 0 and at 1, 0, 0, of 0 and 1, are dark, though lit
 *   before.
 */
TEST(BitPatternsTest, StartsWithTheBandsOfXor) {
  BitPatterns const patterns;
  Frame frame;
  frame.SetVoxels();

  patterns.Draw(frame);

  EXPECT_EQ(CountLit(frame), 256u);
  EXPECT_EQ(frame.GetVoxel(4, 0, 0), 1u);
  EXPECT_EQ(frame.GetVoxel(1, 2, 4), 1u);
  EXPECT_EQ(frame.GetVoxel(0, 0, 0), 0u);
  EXPECT_EQ(frame.GetVoxel(1, 0, 0), 0u);
}

/*!
 * Test that the bands move by the steps added to x ^ y ^ z: at step 3, the
 * voxel at 1, 0, 0 is lit, of 1 + 3, and the one at 7, 0, 0 dark, of 7 + 3.
 */
TEST(BitPatternsTest, MovesTheBandsOfXorAStepAtATime) {
  BitPatterns patterns;
  StepBy(patterns, 3u);
  Frame frame;

  patterns.Draw(frame);

  EXPECT_EQ(CountLit(frame), 256u);
  EXPECT_EQ(frame.GetVoxel(1, 0, 0), 1u);
  EXPECT_EQ(frame.GetVoxel(7, 0, 0), 0u);
}

/*!
 * Test that the second pattern is a Sierpinski tetrahedron, the voxels of
 * which no two coordinates share a bit.
 *
 * - It lights 64 voxels.
 * - The voxel at 1, 2, 4 and at 3, 0, 0 are lit.
 * - The voxel at 1, 1, 0, whose x and y share bit 0, is dark.
 */
TEST(BitPatternsTest, ShowsASierpinskiTetrahedronSecond) {
  BitPatterns patterns;
  StepBy(patterns, kStepsPerPattern);
  Frame frame;

  patterns.Draw(frame);

  EXPECT_EQ(CountLit(frame), 64u);
  EXPECT_EQ(frame.GetVoxel(1, 2, 4), 1u);
  EXPECT_EQ(frame.GetVoxel(3, 0, 0), 1u);
  EXPECT_EQ(frame.GetVoxel(1, 1, 0), 0u);
}

/*!
 * Test that the Sierpinski tetrahedron rises a layer a step, through the top
 * back to the bottom.
 *
 * - A step on, the voxel of 1, 2, 4 is at 1, 2, 5, and 1, 2, 4 is dark.
 * - The bottom layer is what was the top one, whose voxel at 0, 0, 7 alone
 *   was lit: the voxel at 0, 0, 0 is lit, the one at 1, 0, 0 dark.
 */
TEST(BitPatternsTest, RaisesTheSierpinskiTetrahedronALayerAStep) {
  BitPatterns patterns;
  StepBy(patterns, kStepsPerPattern + 1u);
  Frame frame;

  patterns.Draw(frame);

  EXPECT_EQ(CountLit(frame), 64u);
  EXPECT_EQ(frame.GetVoxel(1, 2, 5), 1u);
  EXPECT_EQ(frame.GetVoxel(1, 2, 4), 0u);
  EXPECT_EQ(frame.GetVoxel(0, 0, 0), 1u);
  EXPECT_EQ(frame.GetVoxel(1, 0, 0), 0u);
}

/*!
 * Test that the third pattern is a checkerboard in three dimensions whose
 * squares are 1, 2 and 4 voxels wide in turn, each for 8 steps.
 *
 * - At first, the voxel at 1, 0, 0 is lit and the one at 1, 1, 0 dark.
 * - At step 8, the voxel at 2, 0, 0 is lit and the one at 1, 0, 0 dark.
 * - At step 16, the voxel at 4, 0, 0 is lit and the one at 2, 0, 0 dark.
 * - At step 24, the squares are a voxel wide again.
 * - Each time, half the voxels are lit.
 */
TEST(BitPatternsTest, ShowsACheckerboardOfThreeSizesThird) {
  BitPatterns patterns;
  StepBy(patterns, 2u * kStepsPerPattern);
  Frame frame;

  patterns.Draw(frame);
  EXPECT_EQ(CountLit(frame), 256u);
  EXPECT_EQ(frame.GetVoxel(1, 0, 0), 1u);
  EXPECT_EQ(frame.GetVoxel(1, 1, 0), 0u);

  StepBy(patterns, 8u);
  patterns.Draw(frame);
  EXPECT_EQ(CountLit(frame), 256u);
  EXPECT_EQ(frame.GetVoxel(2, 0, 0), 1u);
  EXPECT_EQ(frame.GetVoxel(1, 0, 0), 0u);

  StepBy(patterns, 8u);
  patterns.Draw(frame);
  EXPECT_EQ(CountLit(frame), 256u);
  EXPECT_EQ(frame.GetVoxel(4, 0, 0), 1u);
  EXPECT_EQ(frame.GetVoxel(2, 0, 0), 0u);

  StepBy(patterns, 8u);
  patterns.Draw(frame);
  EXPECT_EQ(CountLit(frame), 256u);
  EXPECT_EQ(frame.GetVoxel(1, 0, 0), 1u);
  EXPECT_EQ(frame.GetVoxel(1, 1, 0), 0u);
}

/*!
 * Test that the fourth pattern is the planes across the diagonal whose
 * x + y + z is a multiple of 4.
 *
 * - It lights 128 voxels.
 * - The voxel at 0, 0, 0 and at 1, 1, 2 are lit.
 * - The voxel at 1, 0, 0 is dark.
 */
TEST(BitPatternsTest, ShowsPlanesAcrossTheDiagonalFourth) {
  BitPatterns patterns;
  StepBy(patterns, 3u * kStepsPerPattern);
  Frame frame;

  patterns.Draw(frame);

  EXPECT_EQ(CountLit(frame), 128u);
  EXPECT_EQ(frame.GetVoxel(0, 0, 0), 1u);
  EXPECT_EQ(frame.GetVoxel(1, 1, 2), 1u);
  EXPECT_EQ(frame.GetVoxel(1, 0, 0), 0u);
}

/*!
 * Test that the planes across the diagonal move toward 0, 0, 0 by a sum a
 * step: a step on, the voxel at 3, 0, 0 is lit and the one at 0, 0, 0 dark.
 */
TEST(BitPatternsTest, MovesThePlanesTowardTheCornerAtZero) {
  BitPatterns patterns;
  StepBy(patterns, (3u * kStepsPerPattern) + 1u);
  Frame frame;

  patterns.Draw(frame);

  EXPECT_EQ(CountLit(frame), 128u);
  EXPECT_EQ(frame.GetVoxel(3, 0, 0), 1u);
  EXPECT_EQ(frame.GetVoxel(0, 0, 0), 0u);
}

/*!
 * Test that it is done after the fourth pattern, at step 256 and not at step
 * 255, and then dark.
 *
 * - After step 255, it is not done, and the planes are lit.
 * - After step 256, it is, and no voxel is lit.
 */
TEST(BitPatternsTest, IsDoneDarkAfterTheFourthPattern) {
  BitPatterns patterns;
  StepBy(patterns, (4u * kStepsPerPattern) - 1u);
  ASSERT_FALSE(patterns.IsDone());
  Frame frame;
  patterns.Draw(frame);
  ASSERT_EQ(CountLit(frame), 128u);

  patterns.Step();
  patterns.Draw(frame);

  EXPECT_TRUE(patterns.IsDone());
  EXPECT_EQ(CountLit(frame), 0u);
}

/*!
 * Test that steps past its end leave it done and dark.
 */
TEST(BitPatternsTest, StaysDarkAtItsEnd) {
  BitPatterns patterns;
  StepBy(patterns, 5u * kStepsPerPattern);
  Frame frame;
  frame.SetVoxels();

  patterns.Draw(frame);

  EXPECT_TRUE(patterns.IsDone());
  EXPECT_EQ(CountLit(frame), 0u);
}

/*!
 * Test that a step takes 50 ms where it is made with no time of its own.
 */
TEST(BitPatternsTest, StepsEach50Milliseconds) {
  BitPatterns const effect{};

  EXPECT_EQ(effect.GetMillisecondsPerStep(), 50u);
}

/*!
 * Test that a step takes the time it is made with.
 */
TEST(BitPatternsTest, StepsEachTimeItIsMadeWith) {
  BitPatterns const effect{25u};

  EXPECT_EQ(effect.GetMillisecondsPerStep(), 25u);
}

}  // namespace
}  // namespace ledcube
