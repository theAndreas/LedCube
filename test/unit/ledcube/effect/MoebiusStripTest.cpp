// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/effect/MoebiusStrip.h"

#include <gtest/gtest.h>
#include <stdint.h>

#include "ledcube/Frame.h"
#include "ledcube/animation/Animation.h"
#include "test/support/fixtures/unit/ledcube/effect/MoebiusStripFixture.h"
#include "test/support/frames.h"
#include "test/support/stepping.h"

namespace ledcube {
namespace {

/*!
 * Test that MoebiusStrip has the members a Player calls, of the types
 * Animation.h names, as the compiler checks.
 */
TEST_F(MoebiusStripTest, MeetsTheContractOfAnAnimation) {
  static_assert(internal::IsAnimation<MoebiusStrip>::value,
                "MoebiusStrip is an animation a Player can play");
}

/*!
 * Test that the strip turns over by half a turn round the axis: it lies flat at
 * the back, at x 7, where only the middle layers are lit, and stands upright at
 * the front, as high as the cube.
 */
TEST_F(MoebiusStripTest, LiesFlatOnOneSideAndStandsUprightOnTheOther) {
  Frame const strip{SeenOverARound()};

  EXPECT_NE(strip.GetVoxel(7u, 4u, 4u), 0u);
  for (uint8_t const z : {uint8_t{0u}, uint8_t{1u}, uint8_t{6u}, uint8_t{7u}}) {
    EXPECT_EQ(strip.GetVoxel(7u, 4u, z), 0u) << "layer " << int{z};
  }
  EXPECT_EQ(strip.GetVoxelsZ(2u, 4u), 0xFFu);
}

/*!
 * Test that the ribbon leaves a gap in the strip at each step of a round, so
 * that its run is seen, and covers half of the strip at least.
 */
TEST_F(MoebiusStripTest, LeavesAGapInTheStrip) {
  uint16_t const strip{CountLit(SeenOverARound())};

  for (uint16_t step{0u}; step < 128u; step++) {
    uint16_t const ribbon{CountLit(SeenAfter<MoebiusStrip>(step))};
    EXPECT_LT(ribbon, strip) << "step " << step;
    EXPECT_GT(ribbon * 2u, strip) << "step " << step;
  }
}

/*!
 * Test that no voxel flickers as the ribbon runs by: over a round of 128 steps,
 * each of the strip goes out no more than twice, as two parts of the strip
 * share the voxels about the axis.
 */
TEST_F(MoebiusStripTest, RunsWithoutAFlicker) {
  EXPECT_LE(MostTimesAVoxelGoesOut(), 2u);
}

/*!
 * Test that it goes on without a jump: after 128 steps, a round, the ribbon is
 * as at the start, its edges swapped, and half a round on it is not.
 */
TEST_F(MoebiusStripTest, IsBackAfterARound) {
  Frame const start{SeenAfter<MoebiusStrip>(0u)};

  EXPECT_NE(CountDiffering(start, SeenAfter<MoebiusStrip>(64u)), 0u);
  EXPECT_EQ(CountDiffering(start, SeenAfter<MoebiusStrip>(128u)), 0u);
}

/*!
 * Test that it is not done after 1000 steps: it runs on and on.
 */
TEST_F(MoebiusStripTest, IsNeverDone) {
  MoebiusStrip effect;

  StepBy(effect, 1000u);

  EXPECT_FALSE(effect.IsDone());
}

/*!
 * Test that 30 steps in it draws the same on a frame with every voxel lit as on
 * a dark one.
 */
TEST_F(MoebiusStripTest, DarkensWhatTheFrameHeld) {
  MoebiusStrip effect;
  StepBy(effect, 30u);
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
TEST_F(MoebiusStripTest, StepsEach40Milliseconds) {
  MoebiusStrip const effect;

  EXPECT_EQ(effect.GetMillisecondsPerStep(), 40u);
}

/*!
 * Test that a step takes the time it is made with.
 */
TEST_F(MoebiusStripTest, StepsEachTimeItIsMadeWith) {
  MoebiusStrip const effect{25u};

  EXPECT_EQ(effect.GetMillisecondsPerStep(), 25u);
}

}  // namespace
}  // namespace ledcube
