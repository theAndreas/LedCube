// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/effect/Well.h"

#include <gtest/gtest.h>
#include <stdint.h>

#include "ledcube/Frame.h"
#include "ledcube/animation/Animation.h"
#include "test/support/fixtures/unit/ledcube/effect/WellFixture.h"
#include "test/support/frames.h"
#include "test/support/stepping.h"

namespace ledcube {
namespace {

/*!
 * Test that Well has the members a Player calls, of the types Animation.h
 * names, as the compiler checks.
 */
TEST_F(WellTest, MeetsTheContractOfAnAnimation) {
  static_assert(internal::IsAnimation<Well>::value,
                "Well is an animation a Player can play");
}

/*!
 * Test that the empty bucket goes down the shaft from layer 4, a voxel each 16
 * steps, from the middle of the first on, until the water at the ground hides
 * it.
 */
TEST_F(WellTest, LowersTheBucket) {
  EXPECT_EQ(TopOfTheBucket(SeenAfter<Well>(7u)), 4u);
  EXPECT_EQ(TopOfTheBucket(SeenAfter<Well>(8u)), 3u);
  EXPECT_EQ(TopOfTheBucket(SeenAfter<Well>(24u)), 2u);
  EXPECT_EQ(TopOfTheBucket(SeenAfter<Well>(40u)), 1u);
  EXPECT_EQ(TopOfTheBucket(SeenAfter<Well>(56u)), 0u);
  EXPECT_EQ(TopOfTheBucket(SeenAfter<Well>(87u)), 0u);
}

/*!
 * Test that the full bucket comes up slower, a voxel each 24 steps: its upper
 * layer is seen at the ground from step 88 on, and in layer 5 from step 175 on.
 */
TEST_F(WellTest, RaisesTheBucket) {
  EXPECT_EQ(TopOfTheBucket(SeenAfter<Well>(88u)), 1u);
  EXPECT_EQ(TopOfTheBucket(SeenAfter<Well>(102u)), 1u);
  EXPECT_EQ(TopOfTheBucket(SeenAfter<Well>(103u)), 2u);
  EXPECT_EQ(TopOfTheBucket(SeenAfter<Well>(127u)), 3u);
  EXPECT_EQ(TopOfTheBucket(SeenAfter<Well>(151u)), 4u);
  EXPECT_EQ(TopOfTheBucket(SeenAfter<Well>(175u)), 5u);
}

/*!
 * Test that the bucket is empty on its way down, full on its way up, and empty
 * again where it pours, from step 184 on.
 */
TEST_F(WellTest, CarriesWaterUp) {
  EXPECT_EQ(LayersOfTheBucket(SeenAfter<Well>(0u)), 1u);
  EXPECT_EQ(LayersOfTheBucket(SeenAfter<Well>(30u)), 1u);
  EXPECT_EQ(LayersOfTheBucket(SeenAfter<Well>(130u)), 2u);
  EXPECT_EQ(LayersOfTheBucket(SeenAfter<Well>(183u)), 2u);
  EXPECT_EQ(LayersOfTheBucket(SeenAfter<Well>(184u)), 1u);
  EXPECT_EQ(LayersOfTheBucket(SeenAfter<Well>(255u)), 1u);
}

/*!
 * Test that the water runs over the edge and falls at the side of the cube: 4
 * voxels of a stream 2 wide.
 *
 * - It begins at step 188 beside the bucket, at y 5 of layer 4.
 * - At step 204 it falls at y 7, its voxels in the layers 4 to 2 and one more
 *   on the edge.
 * - At step 217 its last 2 voxels are at the ground, and at step 224 it is
 * gone.
 */
TEST_F(WellTest, PoursTheWaterOut) {
  EXPECT_EQ(CountLitAtY(SeenAfter<Well>(187u), 7u), 0u);
  EXPECT_EQ(SeenAfter<Well>(187u).GetVoxelsX(5u, 4u), 0u);
  EXPECT_EQ(SeenAfter<Well>(188u).GetVoxelsX(5u, 4u), 0x18u);
  Frame const falling{SeenAfter<Well>(204u)};
  EXPECT_EQ(falling.GetVoxelsX(5u, 4u), 0u);
  EXPECT_EQ(GlyphColumnAt(falling, 3u, 7u), 0x38u);
  EXPECT_EQ(GlyphColumnAt(falling, 4u, 7u), 0x38u);
  EXPECT_EQ(GlyphColumnAt(SeenAfter<Well>(217u), 3u, 7u), 0xC0u);
  EXPECT_EQ(CountLitAtY(SeenAfter<Well>(224u), 7u), 0u);
}

/*!
 * Test that the crank at x 7 turns with the rope: an eighth of a turn each 2
 * steps on the way down, a whole one for a voxel, and the other way on the way
 * up.
 */
TEST_F(WellTest, TurnsTheCrank) {
  EXPECT_NE(SeenAfter<Well>(0u).GetVoxel(7u, 4u, 6u), 0u);
  EXPECT_NE(SeenAfter<Well>(2u).GetVoxel(7u, 4u, 7u), 0u);
  EXPECT_NE(SeenAfter<Well>(4u).GetVoxel(7u, 3u, 7u), 0u);
  EXPECT_NE(SeenAfter<Well>(8u).GetVoxel(7u, 2u, 6u), 0u);
  EXPECT_NE(SeenAfter<Well>(12u).GetVoxel(7u, 3u, 5u), 0u);
  EXPECT_NE(SeenAfter<Well>(16u).GetVoxel(7u, 4u, 6u), 0u);
  EXPECT_NE(SeenAfter<Well>(91u).GetVoxel(7u, 4u, 5u), 0u);
  EXPECT_NE(SeenAfter<Well>(94u).GetVoxel(7u, 3u, 5u), 0u);
}

/*!
 * Test that the rope joins the bucket to the winch in layer 6 on each step.
 */
TEST_F(WellTest, HangsTheBucketOnItsRope) {
  Well effect;

  for (uint16_t step{0u}; step < 256u; step++) {
    Frame frame;
    effect.Draw(frame);
    for (uint8_t z{TopOfTheBucket(frame)}; z <= 6u; z++) {
      EXPECT_NE(frame.GetVoxel(3u, 3u, z), 0u) << "step " << step;
    }
    effect.Step();
  }
}

/*!
 * Test that the well stands still: the water at its ground, 6 x 6 voxels, the
 * edge of its wall in layer 3, and the winch on its two posts.
 */
TEST_F(WellTest, StandsRoundItsShaft) {
  Frame const frame{SeenAfter<Well>(0u)};

  EXPECT_EQ(CountLitInLayer(frame, 0u), 36u);
  EXPECT_EQ(CountLitInLayer(frame, 2u), 4u);
  EXPECT_EQ(CountLitInLayer(frame, 3u), 20u);
  EXPECT_EQ(frame.GetVoxelsX(3u, 5u), 0x4Au);
  EXPECT_EQ(frame.GetVoxelsX(3u, 6u), 0xFEu);
}

/*!
 * Test that it is not done after 1000 steps: it runs on and on.
 */
TEST_F(WellTest, IsNeverDone) {
  Well effect;

  StepBy(effect, 1000u);

  EXPECT_FALSE(effect.IsDone());
}

/*!
 * Test that 20 steps in it draws the same on a frame with every voxel lit as on
 * a dark one.
 */
TEST_F(WellTest, DarkensWhatTheFrameHeld) {
  Well effect;
  StepBy(effect, 20u);
  Frame dark;
  Frame lit;
  lit.SetVoxels();

  effect.Draw(dark);
  effect.Draw(lit);

  EXPECT_NE(CountLit(dark), 0u);
  EXPECT_EQ(CountDiffering(dark, lit), 0u);
}

/*!
 * Test that a step takes 40 ms where it is made with no time of its own.
 */
TEST_F(WellTest, StepsEach40Milliseconds) {
  Well const effect;

  EXPECT_EQ(effect.GetMillisecondsPerStep(), 40u);
}

/*!
 * Test that a step takes the time it is made with.
 */
TEST_F(WellTest, StepsEachTimeItIsMadeWith) {
  Well const effect{25u};

  EXPECT_EQ(effect.GetMillisecondsPerStep(), 25u);
}

}  // namespace
}  // namespace ledcube
