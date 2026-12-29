// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/effect/RollingCube.h"

#include <gtest/gtest.h>
#include <stdint.h>
#include <utl/bit.h>

#include "ledcube/Frame.h"
#include "ledcube/animation/Animation.h"
#include "test/support/fixtures/unit/ledcube/effect/RollingCubeFixture.h"
#include "test/support/frames.h"
#include "test/support/stepping.h"

namespace ledcube {
namespace {

/*!
 * Test that RollingCube has the members a Player calls, of the types
 * Animation.h names, as the compiler checks.
 */
TEST_F(RollingCubeTest, MeetsTheContractOfAnAnimation) {
  static_assert(internal::IsAnimation<RollingCube>::value,
                "RollingCube is an animation a Player can play");
}

/*!
 * Test that a cube of 4 x 4 x 4 voxels lies on a quarter of the floor at the
 * start of each of 100 rolls, 22 steps each, and at the end of the roll before,
 * 6 steps earlier, already.
 */
TEST_F(RollingCubeTest, LiesOnAQuarterOfTheFloorBetweenTwoRolls) {
  RollingCube effect;

  for (uint8_t roll{0u}; roll < 100u; roll++) {
    Frame start;
    Frame landed;
    Frame rested;
    effect.Draw(start);
    StepBy(effect, 16u);
    effect.Draw(landed);
    StepBy(effect, 6u);
    effect.Draw(rested);
    EXPECT_EQ(CountLit(start), 64u) << "roll " << int{roll};
    EXPECT_EQ(LitLayers(start), 0x0Fu) << "roll " << int{roll};
    EXPECT_NE(QuartersCovered(start), 0u) << "roll " << int{roll};
    EXPECT_NE(QuartersCovered(start), QuartersCovered(landed));
    EXPECT_EQ(CountDiffering(landed, rested), 0u) << "roll " << int{roll};
  }
}

/*!
 * Test that it comes to each quarter of the floor within 100 rolls, so that it
 * rolls along both axes and both ways.
 */
TEST_F(RollingCubeTest, ComesToEachQuarterOfTheFloor) {
  RollingCube effect;
  uint8_t seen{0u};

  for (uint8_t roll{0u}; roll < 100u; roll++) {
    Frame frame;
    effect.Draw(frame);
    seen = utl::Bit<uint8_t>::Combine(seen, QuartersCovered(frame));
    StepBy(effect, 22u);
  }

  EXPECT_EQ(seen, 0x0Fu);
}

/*!
 * Test that it keeps its size and stays on the floor while it rolls, over 100
 * rolls: about 64 voxels, a quarter more or less, one of them in the lowest
 * layer.
 */
TEST_F(RollingCubeTest, StaysACubeOnTheFloor) {
  RollingCube effect;

  for (uint16_t step{0u}; step < 2200u; step++) {
    Frame frame;
    effect.Draw(frame);
    EXPECT_GE(CountLit(frame), 48u) << "step " << step;
    EXPECT_LE(CountLit(frame), 80u) << "step " << step;
    EXPECT_NE(CountLitInLayer(frame, 0u), 0u) << "step " << step;
    effect.Step();
  }
}

/*!
 * Test that it tips over its edge: 11 steps in, at about an eighth of a turn,
 * it stands on the edge, higher than it lies, in the middle of the floor.
 */
TEST_F(RollingCubeTest, TipsOverItsEdge) {
  Frame const tipped{SeenAfter<RollingCube>(11u)};

  EXPECT_NE(CountLitInLayer(tipped, 4u), 0u);
  EXPECT_NE(CountLitAtX(tipped, 3u), 0u);
  EXPECT_NE(CountLitAtX(tipped, 4u), 0u);
  EXPECT_LE(CountLitInLayer(tipped, 0u), 8u);
}

/*!
 * Test that it falls the faster the further it has tipped: the first half of
 * the 16 steps of a roll changes less than the second.
 */
TEST_F(RollingCubeTest, FallsFasterAndFaster) {
  Frame const start{SeenAfter<RollingCube>(0u)};
  Frame const half{SeenAfter<RollingCube>(8u)};
  Frame const landed{SeenAfter<RollingCube>(16u)};

  EXPECT_LT(CountDiffering(start, half), CountDiffering(half, landed));
}

/*!
 * Test that it is not done after 1000 steps: it runs on and on.
 */
TEST_F(RollingCubeTest, IsNeverDone) {
  RollingCube effect;

  StepBy(effect, 1000u);

  EXPECT_FALSE(effect.IsDone());
}

/*!
 * Test that 30 steps in it draws the same on a frame with every voxel lit as on
 * a dark one.
 */
TEST_F(RollingCubeTest, DarkensWhatTheFrameHeld) {
  RollingCube effect;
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
TEST_F(RollingCubeTest, StepsEach40Milliseconds) {
  RollingCube const effect;

  EXPECT_EQ(effect.GetMillisecondsPerStep(), 40u);
}

/*!
 * Test that a step takes the time it is made with.
 */
TEST_F(RollingCubeTest, StepsEachTimeItIsMadeWith) {
  RollingCube const effect{25u};

  EXPECT_EQ(effect.GetMillisecondsPerStep(), 25u);
}

}  // namespace
}  // namespace ledcube
