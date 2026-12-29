// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/effect/FerrisWheel.h"

#include <gtest/gtest.h>
#include <stdint.h>

#include "ledcube/Frame.h"
#include "ledcube/animation/Animation.h"
#include "test/support/fixtures/unit/ledcube/effect/FerrisWheelFixture.h"
#include "test/support/frames.h"
#include "test/support/stepping.h"

namespace ledcube {
namespace {

/*!
 * Test that FerrisWheel has the members a Player calls, of the types
 * Animation.h names, as the compiler checks.
 */
TEST_F(FerrisWheelTest, MeetsTheContractOfAnAnimation) {
  static_assert(internal::IsAnimation<FerrisWheel>::value,
                "FerrisWheel is an animation a Player can play");
}

/*!
 * Test that six cabins hang in the wheel, upright, 2 x 2 voxels each, at each
 * of the 256 steps of a turn, and that no two overlap: they light 24 voxels of
 * a plane. Where two touch, more cells of 2 x 2 are lit than there are cabins.
 */
TEST_F(FerrisWheelTest, KeepsSixCabinsUpright) {
  FerrisWheel effect;

  for (uint16_t step{0u}; step < 256u; step++) {
    Frame frame;
    effect.Draw(frame);
    EXPECT_GE(CountCabins(frame), 6u) << "step " << step;
    EXPECT_EQ(CountLitAtX(frame, 3u), 24u) << "step " << step;
    effect.Step();
  }
}

/*!
 * Test that the wheel is the same from the front as from behind: a cabin is two
 * voxels deep, and the spokes lie before and behind them.
 */
TEST_F(FerrisWheelTest, IsTheSameFromBothSides) {
  Frame const frame{SeenAfter<FerrisWheel>(20u)};

  EXPECT_EQ(CountLitAtX(frame, 3u), CountLitAtX(frame, 4u));
  EXPECT_EQ(CountLitAtX(frame, 2u), CountLitAtX(frame, 5u));
  EXPECT_NE(CountLitAtX(frame, 2u), 0u);
}

/*!
 * Test that it stands on two legs, before and behind, which stand still: the
 * plane at x 1 is the same at each quarter of a turn, reaches the ground, and
 * the outer planes are dark.
 */
TEST_F(FerrisWheelTest, StandsOnItsLegs) {
  Frame const start{SeenAfter<FerrisWheel>(0u)};
  Frame const later{SeenAfter<FerrisWheel>(64u)};

  EXPECT_NE(start.GetVoxelsY(1u, 0u), 0u);
  EXPECT_NE(start.GetVoxelsY(6u, 0u), 0u);
  EXPECT_EQ(CountLitAtX(start, 1u), CountLitAtX(later, 1u));
  EXPECT_EQ(start.GetVoxelsY(1u, 0u), later.GetVoxelsY(1u, 0u));
  EXPECT_EQ(CountLitAtX(start, 0u), 0u);
  EXPECT_EQ(CountLitAtX(start, 7u), 0u);
}

/*!
 * Test that it turns: a sixth of a turn later, some 43 steps, a cabin is where
 * the next was, and between them it is not.
 */
TEST_F(FerrisWheelTest, Turns) {
  Frame const start{SeenAfter<FerrisWheel>(0u)};

  EXPECT_NE(CountDiffering(start, SeenAfter<FerrisWheel>(21u)), 0u);
  EXPECT_LT(CountDiffering(start, SeenAfter<FerrisWheel>(43u)),
            CountDiffering(start, SeenAfter<FerrisWheel>(21u)));
}

/*!
 * Test that it goes on without a jump: after 256 steps, a whole turn, it is as
 * at the start.
 */
TEST_F(FerrisWheelTest, StartsOverWithoutAJump) {
  EXPECT_EQ(
      CountDiffering(SeenAfter<FerrisWheel>(0u), SeenAfter<FerrisWheel>(256u)),
      0u);
}

/*!
 * Test that it is not done after 1000 steps: it runs on and on.
 */
TEST_F(FerrisWheelTest, IsNeverDone) {
  FerrisWheel effect;

  StepBy(effect, 1000u);

  EXPECT_FALSE(effect.IsDone());
}

/*!
 * Test that 30 steps in it draws the same on a frame with every voxel lit as on
 * a dark one.
 */
TEST_F(FerrisWheelTest, DarkensWhatTheFrameHeld) {
  FerrisWheel effect;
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
TEST_F(FerrisWheelTest, StepsEach40Milliseconds) {
  FerrisWheel const effect;

  EXPECT_EQ(effect.GetMillisecondsPerStep(), 40u);
}

/*!
 * Test that a step takes the time it is made with.
 */
TEST_F(FerrisWheelTest, StepsEachTimeItIsMadeWith) {
  FerrisWheel const effect{25u};

  EXPECT_EQ(effect.GetMillisecondsPerStep(), 25u);
}

}  // namespace
}  // namespace ledcube
