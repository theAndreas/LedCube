// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/effect/BouncingBox.h"

#include <gtest/gtest.h>
#include <stdint.h>

#include "ledcube/Frame.h"
#include "ledcube/animation/Animation.h"
#include "ledcube/effect/random.h"
#include "test/support/fixtures/unit/ledcube/effect/BouncingBoxFixture.h"
#include "test/support/frames.h"

namespace ledcube {
namespace {

/*!
 * Test that BouncingBox has the members a Player calls, of the types
 * Animation.h names, as the compiler checks.
 */
TEST_F(BouncingBoxTest, MeetsTheContractOfAnAnimation) {
  static_assert(internal::IsAnimation<BouncingBox>::kValue,
                "BouncingBox is an animation a Player can play");
}

/*!
 * Test that before a step the box is the edges of 3 x 3 x 3 voxels in the
 * corner at 0, 0, 0, on a frame it darkens first.
 *
 * - 20 voxels are lit.
 * - Its edge along x at y 0 and z 0 is x 0 to 2.
 */
TEST_F(BouncingBoxTest, StartsInTheCornerAtZero) {
  BouncingBox const box;
  Frame frame;
  frame.SetVoxels();

  box.Draw(frame);

  EXPECT_EQ(CountLit(frame), 20u);
  EXPECT_EQ(frame.GetVoxelsXFast(0, 0), 0x07u);
}

/*!
 * Test that after 5 steps of seed 1, 20 quarters of a voxel along x, 10
 * along y and 15 along z, the box's lowest corner is at 5, 3, 4, rounded to
 * the nearest voxel.
 *
 * - The voxels at 5, 3, 4 and at 7, 5, 6, its opposite corners, are lit.
 * - The voxel at 4, 3, 4, beside it, is dark.
 */
TEST_F(BouncingBoxTest, MovesAtASpeedOfItsOwnAlongEachAxis) {
  BouncingBox box;
  StepBy(box, 5u);
  Frame frame;

  box.Draw(frame);

  EXPECT_EQ(frame.GetVoxelFast(5, 3, 4), 1u);
  EXPECT_EQ(frame.GetVoxelFast(7, 5, 6), 1u);
  EXPECT_EQ(frame.GetVoxelFast(4, 3, 4), 0u);
}

/*!
 * Test that at step 6, after its face reached the face of the cube at x 7,
 * the box turns back along x, its lowest corner at 4, 3, 5: its edge along x
 * at y 3 and z 5 is x 4 to 6.
 */
TEST_F(BouncingBoxTest, BouncesOffAFaceOfTheCube) {
  BouncingBox box;
  StepBy(box, 6u);
  Frame frame;

  box.Draw(frame);

  EXPECT_EQ(frame.GetVoxelsXFast(3, 5), 0x70u);
}

/*!
 * Test that for each of 16 seeds, the box stays within the cube at each of
 * its 100 steps: all 20 voxels of its edges are lit.
 */
TEST_F(BouncingBoxTest, StaysWithinTheCube) {
  for (uint32_t seed{1u}; seed <= 16u; seed++) {
    SeedEffects(seed);
    BouncingBox box;
    for (uint8_t step{1u}; step <= 100u; step++) {
      Frame frame;

      box.Step();
      box.Draw(frame);

      ASSERT_EQ(CountLit(frame), 20u)
          << "seed " << seed << ", step " << static_cast<unsigned>(step);
    }
  }
}

/*!
 * Test that it is done at step 100 and not at step 99.
 *
 * - After step 99, it is not done.
 * - After step 100, it is.
 */
TEST_F(BouncingBoxTest, IsDoneAfter100Steps) {
  BouncingBox box;
  StepBy(box, 99u);
  ASSERT_FALSE(box.IsDone());

  box.Step();

  EXPECT_TRUE(box.IsDone());
}

/*!
 * Test that a step takes 50 ms, also where the compiler computes it.
 */
TEST_F(BouncingBoxTest, StepsEach50Milliseconds) {
  static_assert(BouncingBox::GetMillisecondsPerStep() == 50u, "50 ms");

  EXPECT_EQ(BouncingBox::GetMillisecondsPerStep(), 50u);
}

/*!
 * Test that steps past its end leave the box where it was at step 100.
 */
TEST_F(BouncingBoxTest, StaysAtItsEnd) {
  BouncingBox box;
  StepBy(box, 100u);
  Frame at_end;
  box.Draw(at_end);
  Frame later;

  StepBy(box, 10u);
  box.Draw(later);

  EXPECT_EQ(CountDiffering(at_end, later), 0u);
}

}  // namespace
}  // namespace ledcube
