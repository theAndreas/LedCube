// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/effect/Seesaw.h"

#include <gtest/gtest.h>
#include <stdint.h>

#include "ledcube/Frame.h"
#include "ledcube/animation/Animation.h"
#include "test/support/fixtures/unit/ledcube/effect/SeesawFixture.h"
#include "test/support/frames.h"
#include "test/support/stepping.h"

namespace ledcube {
namespace {

/*!
 * Test that Seesaw has the members a Player calls, of the types Animation.h
 * names, as the compiler checks.
 */
TEST_F(SeesawTest, MeetsTheContractOfAnAnimation) {
  static_assert(internal::IsAnimation<Seesaw>::value,
                "Seesaw is an animation a Player can play");
}

/*!
 * Test that the weights throw each other up by turns, seen by their columns
 * with the plank below them.
 *
 * - The weight at x 0 presses its end down within 4 steps, from layer 2 to 0,
 *   and lifts the other.
 * - The one at x 7 is up in the layers 6 and 7 after 14 steps more, and back on
 *   its end after 28.
 * - Then it is the other way round.
 */
TEST_F(SeesawTest, ThrowsTheWeightsByTurns) {
  EXPECT_EQ(WeightsAfter(0u), (Weights{0x1Cu, 0x07u}));
  EXPECT_EQ(WeightsAfter(2u), (Weights{0x0Eu, 0x0Eu}));
  EXPECT_EQ(WeightsAfter(4u), (Weights{0x07u, 0x1Cu}));
  EXPECT_EQ(WeightsAfter(18u), (Weights{0x07u, 0xC4u}));
  EXPECT_EQ(WeightsAfter(32u), (Weights{0x07u, 0x1Cu}));
  EXPECT_EQ(WeightsAfter(36u), (Weights{0x1Cu, 0x07u}));
  EXPECT_EQ(WeightsAfter(50u), (Weights{0xC4u, 0x07u}));
}

/*!
 * Test that a weight flies in an arc, fast at first and slowly at the top: it
 * is 1, 2 and 3 layers above its end 2, 5 and 9 steps after it was thrown, and
 * falls as it rose.
 */
TEST_F(SeesawTest, ThrowsInAnArc) {
  EXPECT_EQ(WeightsAfter(5u).right, 0x1Cu);
  EXPECT_EQ(WeightsAfter(6u).right, 0x34u);
  EXPECT_EQ(WeightsAfter(9u).right, 0x64u);
  EXPECT_EQ(WeightsAfter(13u).right, 0xC4u);
  EXPECT_EQ(WeightsAfter(23u).right, 0xC4u);
  EXPECT_EQ(WeightsAfter(24u).right, 0x64u);
  EXPECT_EQ(WeightsAfter(31u).right, 0x1Cu);
}

/*!
 * Test that the plank, 4 voxels wide, tips about its pivot below its middle:
 * tipped, its ends are a layer lower and higher than its middle, and halfway
 * it is level.
 */
TEST_F(SeesawTest, TipsThePlank) {
  Frame const tipped{SeenAfter<Seesaw>(0u)};
  Frame const level{SeenAfter<Seesaw>(2u)};

  EXPECT_EQ(tipped.GetVoxelsX(2u, 0u), 0xD8u);
  EXPECT_EQ(tipped.GetVoxelsX(2u, 1u), 0x3Cu);
  EXPECT_EQ(tipped.GetVoxelsX(2u, 2u), 0x03u);
  EXPECT_EQ(level.GetVoxelsX(2u, 0u), 0x18u);
  EXPECT_EQ(level.GetVoxelsX(2u, 1u), 0xFFu);
  EXPECT_EQ(level.GetVoxelsY(0u, 1u), 0x3Cu);
  EXPECT_EQ(level.GetVoxelsY(3u, 0u), 0x3Cu);
}

/*!
 * Test that it is back at its start after 64 steps, and not after 32.
 */
TEST_F(SeesawTest, StartsAnewAfterBothThrows) {
  Frame const start{SeenAfter<Seesaw>(0u)};

  EXPECT_EQ(CountDiffering(start, SeenAfter<Seesaw>(64u)), 0u);
  EXPECT_NE(CountDiffering(start, SeenAfter<Seesaw>(32u)), 0u);
}

/*!
 * Test that it is not done after 1000 steps: it runs on and on.
 */
TEST_F(SeesawTest, IsNeverDone) {
  Seesaw effect;

  StepBy(effect, 1000u);

  EXPECT_FALSE(effect.IsDone());
}

/*!
 * Test that 20 steps in it draws the same on a frame with every voxel lit as on
 * a dark one.
 */
TEST_F(SeesawTest, DarkensWhatTheFrameHeld) {
  Seesaw effect;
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
TEST_F(SeesawTest, StepsEach40Milliseconds) {
  Seesaw const effect;

  EXPECT_EQ(effect.GetMillisecondsPerStep(), 40u);
}

/*!
 * Test that a step takes the time it is made with.
 */
TEST_F(SeesawTest, StepsEachTimeItIsMadeWith) {
  Seesaw const effect{25u};

  EXPECT_EQ(effect.GetMillisecondsPerStep(), 25u);
}

}  // namespace
}  // namespace ledcube
