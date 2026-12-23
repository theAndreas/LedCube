// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/effect/GrowingBox.h"

#include <gtest/gtest.h>
#include <stdint.h>

#include "ledcube/Frame.h"
#include "ledcube/animation/Animation.h"
#include "ledcube/effect/random.h"
#include "test/support/fixtures/unit/ledcube/effect/GrowingBoxFixture.h"
#include "test/support/frames.h"

namespace ledcube {
namespace {

/*!
 * Test that GrowingBox has the members a Player calls, of the types
 * Animation.h names, as the compiler checks.
 */
TEST_F(GrowingBoxTest, MeetsTheContractOfAnAnimation) {
  static_assert(internal::IsAnimation<GrowingBox>::kValue,
                "GrowingBox is an animation a Player can play");
}

/*!
 * Test that a frame lit in full before the first step keeps none of its
 * voxels lit.
 */
TEST_F(GrowingBoxTest, StartsDark) {
  GrowingBox const box;
  Frame frame;
  frame.SetVoxels();

  box.Draw(frame);

  EXPECT_EQ(CountLit(frame), 0u);
}

/*!
 * Test that the first step of seed 1 lights the voxel in the corner at
 * 7, 0, 0 alone.
 */
TEST_F(GrowingBoxTest, StartsAsTheVoxelInACornerOfChance) {
  GrowingBox box;
  StepBy(box, 1u);
  Frame frame;

  box.Draw(frame);

  EXPECT_EQ(CountLit(frame), 1u);
  EXPECT_EQ(frame.GetVoxel(7, 0, 0), 1u);
}

/*!
 * Test that at step 3 the box is the 20 voxels of the edges of 3 x 3 x 3
 * voxels in its corner, hollow at its faces.
 *
 * - Its edge along x at y 0 and z 0 is x 5 to 7.
 * - At y 0 and z 1, only its two edges along z: x 5 and 7.
 * - At y 1 and z 1, within two of its faces, none.
 */
TEST_F(GrowingBoxTest, GrowsByAVoxelAStep) {
  GrowingBox box;
  StepBy(box, 3u);
  Frame frame;

  box.Draw(frame);

  EXPECT_EQ(CountLit(frame), 20u);
  EXPECT_EQ(frame.GetVoxelsX(0, 0), 0xE0u);
  EXPECT_EQ(frame.GetVoxelsX(0, 1), 0xA0u);
  EXPECT_EQ(frame.GetVoxelsX(1, 1), 0x00u);
}

/*!
 * Test that at step 8 the box is the 80 voxels of the edges of the cube.
 */
TEST_F(GrowingBoxTest, GrowsToTheEdgesOfTheCube) {
  GrowingBox box;
  StepBy(box, 8u);
  Frame frame;

  box.Draw(frame);

  EXPECT_EQ(CountLit(frame), 80u);
  EXPECT_EQ(frame.GetVoxelsX(0, 0), 0xFFu);
  EXPECT_EQ(frame.GetVoxelsX(3, 0), 0x81u);
}

/*!
 * Test that at step 9 the box is a voxel smaller, kept in the second corner,
 * at 0, 7, 7, and gone from the first.
 *
 * - Its edge along x at y 7 and z 7 is x 0 to 6.
 * - The voxel at 7, 0, 0, the first corner, is dark.
 */
TEST_F(GrowingBoxTest, ShrinksIntoTheSecondCorner) {
  GrowingBox box;
  StepBy(box, 9u);
  Frame frame;

  box.Draw(frame);

  EXPECT_EQ(frame.GetVoxelsX(7, 7), 0x7Fu);
  EXPECT_EQ(frame.GetVoxel(7, 0, 0), 0u);
}

/*!
 * Test that it is done at step 15, as the voxel in the second corner alone,
 * and not at step 14.
 *
 * - After step 14, it is not done.
 * - After step 15, it is, and lights the voxel at 0, 7, 7 alone.
 */
TEST_F(GrowingBoxTest, IsDoneAsTheVoxelInTheSecondCorner) {
  GrowingBox box;
  StepBy(box, 14u);
  ASSERT_FALSE(box.IsDone());
  Frame frame;

  box.Step();
  box.Draw(frame);

  EXPECT_TRUE(box.IsDone());
  EXPECT_EQ(CountLit(frame), 1u);
  EXPECT_EQ(frame.GetVoxel(0, 7, 7), 1u);
}

/*!
 * Test that a step takes 100 ms where it is made with no time of its own.
 */
TEST_F(GrowingBoxTest, StepsEach100Milliseconds) {
  GrowingBox const effect{};

  EXPECT_EQ(effect.GetMillisecondsPerStep(), 100u);
}

/*!
 * Test that a step takes the time it is made with.
 */
TEST_F(GrowingBoxTest, StepsEachTimeItIsMadeWith) {
  GrowingBox const effect{25u};

  EXPECT_EQ(effect.GetMillisecondsPerStep(), 25u);
}

/*!
 * Test that steps past its end leave the voxel in the second corner.
 */
TEST_F(GrowingBoxTest, StaysAtItsEnd) {
  GrowingBox box;
  StepBy(box, 20u);
  Frame frame;

  box.Draw(frame);

  EXPECT_TRUE(box.IsDone());
  EXPECT_EQ(CountLit(frame), 1u);
  EXPECT_EQ(frame.GetVoxel(0, 7, 7), 1u);
}

/*!
 * Test that the first step of each seed lights the voxel of the corner the
 * case grows from, alone.
 */
TEST_P(GrowingBoxCornerTest, GrowsFromTheCornerOfItsSeed) {
  CornerCase const& sample{GetParam()};
  SeedEffects(sample.seed);
  GrowingBox box;
  StepBy(box, 1u);
  Frame frame;

  box.Draw(frame);

  EXPECT_EQ(CountLit(frame), 1u);
  EXPECT_EQ(frame.GetVoxel(sample.from.x, sample.from.y, sample.from.z), 1u);
}

/*!
 * Test that the last step of each seed lights the voxel of the corner the
 * case shrinks into, another than it grew from, alone.
 */
TEST_P(GrowingBoxCornerTest, ShrinksIntoAnotherCorner) {
  CornerCase const& sample{GetParam()};
  SeedEffects(sample.seed);
  GrowingBox box;
  StepBy(box, 15u);
  Frame frame;

  box.Draw(frame);

  EXPECT_EQ(CountLit(frame), 1u);
  EXPECT_EQ(frame.GetVoxel(sample.into.x, sample.into.y, sample.into.z), 1u);
}

INSTANTIATE_TEST_SUITE_P(
    Corners, GrowingBoxCornerTest,
    ::testing::Values(
        CornerCase{"OneOn", 9u, Voxel{0, 0, 0}, Voxel{7, 0, 0}},
        CornerCase{"SevenOnPastTheLast", 3u, Voxel{0, 7, 0}, Voxel{7, 0, 0}},
        CornerCase{"OneOnIntoTheLast", 5u, Voxel{0, 7, 7}, Voxel{7, 7, 7}}),
    NameOf);

}  // namespace
}  // namespace ledcube
