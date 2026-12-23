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
  EXPECT_EQ(frame.GetVoxelsX(0, 0), 0x07u);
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

  EXPECT_EQ(frame.GetVoxel(5, 3, 4), 1u);
  EXPECT_EQ(frame.GetVoxel(7, 5, 6), 1u);
  EXPECT_EQ(frame.GetVoxel(4, 3, 4), 0u);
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

  EXPECT_EQ(frame.GetVoxelsX(3, 5), 0x70u);
}

/*!
 * Test that at step 10 of seed 1, its lowest corner back at quarter 0 along
 * x, the box lies at the face of the cube at x 0, at 0, 5, 3: its edge along
 * x at y 5 and z 3 is x 0 to 2.
 */
TEST_F(BouncingBoxTest, ComesBackToTheFaceAtZero) {
  BouncingBox box;
  StepBy(box, 10u);
  Frame frame;

  box.Draw(frame);

  EXPECT_EQ(frame.GetVoxelsX(5, 3), 0x07u);
}

/*!
 * Test that at step 11, after the face at x 0, the box turns up along x
 * again, its lowest corner at 1, 5, 2: its edge along x at y 5 and z 2 is x 1
 * to 3.
 */
TEST_F(BouncingBoxTest, BouncesOffTheFaceAtZero) {
  BouncingBox box;
  StepBy(box, 11u);
  Frame frame;

  box.Draw(frame);

  EXPECT_EQ(frame.GetVoxelsX(5, 2), 0x0Eu);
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
 * Test that a step takes 50 ms where it is made with no time of its own.
 */
TEST_F(BouncingBoxTest, StepsEach50Milliseconds) {
  BouncingBox const effect{};

  EXPECT_EQ(effect.GetMillisecondsPerStep(), 50u);
}

/*!
 * Test that a step takes the time it is made with.
 */
TEST_F(BouncingBoxTest, StepsEachTimeItIsMadeWith) {
  BouncingBox const effect{25u};

  EXPECT_EQ(effect.GetMillisecondsPerStep(), 25u);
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

/*!
 * Test that each seed gives each axis the speed of the case: after 4 steps,
 * the row along x of the box at the y and z of its lowest corner starts at
 * the x of the case.
 */
TEST_P(BouncingBoxSpeedTest, GivesEachAxisASpeedOfChance) {
  SpeedCase const& sample{GetParam()};
  SeedEffects(sample.seed);
  BouncingBox box;
  StepBy(box, 4u);
  Frame frame;

  box.Draw(frame);

  EXPECT_EQ(frame.GetVoxelsX(sample.y, sample.z), sample.row);
}

INSTANTIATE_TEST_SUITE_P(
    Speeds, BouncingBoxSpeedTest,
    ::testing::Values(SpeedCase{"X2Y3Z4", 9u, 3u, 4u, 0x1Cu},
                      SpeedCase{"X2Y4Z3", 6u, 4u, 3u, 0x1Cu},
                      SpeedCase{"X3Y2Z4", 2u, 2u, 4u, 0x38u},
                      SpeedCase{"X3Y4Z2", 7u, 4u, 2u, 0x38u},
                      SpeedCase{"X4Y2Z3", 1u, 2u, 3u, 0x70u},
                      SpeedCase{"X4Y3Z2", 3u, 3u, 2u, 0x70u}),
    NameOf);

}  // namespace
}  // namespace ledcube
