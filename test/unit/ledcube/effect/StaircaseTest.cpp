// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/effect/Staircase.h"

#include <gtest/gtest.h>
#include <stdint.h>

#include <string>

#include "ledcube/Frame.h"
#include "ledcube/animation/Animation.h"
#include "test/support/fixtures/unit/ledcube/effect/StaircaseFixture.h"
#include "test/support/frames.h"
#include "test/support/stepping.h"

namespace ledcube {
namespace {

/*!
 * Test that Staircase has the members a Player calls, of the types Animation.h
 * names, as the compiler checks.
 */
TEST_F(StaircaseTest, MeetsTheContractOfAnAnimation) {
  static_assert(internal::IsAnimation<Staircase>::value,
                "Staircase is an animation a Player can play");
}

/*!
 * Test that the stairs stand on each step: 4 of them, 2 voxels long each, solid
 * from the floor up to layer 3 at x 0 and up to layer 0 at x 7, seen at y 0,
 * where no ball comes.
 */
TEST_F(StaircaseTest, HasFourStairs) {
  Staircase effect;

  for (uint8_t step{0u}; step < 40u; step++) {
    Frame frame;
    effect.Draw(frame);
    EXPECT_EQ(frame.GetVoxelsX(0u, 0u), 0xFFu) << "step " << int{step};
    EXPECT_EQ(frame.GetVoxelsX(0u, 1u), 0x3Fu) << "step " << int{step};
    EXPECT_EQ(frame.GetVoxelsX(0u, 2u), 0x0Fu) << "step " << int{step};
    EXPECT_EQ(frame.GetVoxelsX(0u, 3u), 0x03u) << "step " << int{step};
    EXPECT_EQ(frame.GetVoxelsX(0u, 4u), 0x00u) << "step " << int{step};
    effect.Step();
  }
}

/*!
 * Test that a ball hops down stair by stair, 8 steps each: the ball at y 1 is
 * not there at the start, on the highest stair after 8 steps, on the lowest
 * after 32, and gone after 40.
 */
TEST_F(StaircaseTest, LetsABallHopDown) {
  EXPECT_EQ(PlaceOfTheBall(SeenAfter<Staircase>(0u), 1u), "none");
  EXPECT_EQ(PlaceOfTheBall(SeenAfter<Staircase>(8u), 1u), "x0 z4 8");
  EXPECT_EQ(PlaceOfTheBall(SeenAfter<Staircase>(16u), 1u), "x2 z3 8");
  EXPECT_EQ(PlaceOfTheBall(SeenAfter<Staircase>(24u), 1u), "x4 z2 8");
  EXPECT_EQ(PlaceOfTheBall(SeenAfter<Staircase>(32u), 1u), "x6 z1 8");
  EXPECT_EQ(PlaceOfTheBall(SeenAfter<Staircase>(40u), 1u), "none");
}

/*!
 * Test that a hop goes up by a voxel first, then on by one, and over the edge
 * at the height of the stair it leaves, never into it; and that a ball comes
 * into the cube, and leaves it, by a half.
 */
TEST_F(StaircaseTest, HopsOverTheEdge) {
  EXPECT_EQ(PlaceOfTheBall(SeenAfter<Staircase>(4u), 1u), "x0 z6 4");
  EXPECT_EQ(PlaceOfTheBall(SeenAfter<Staircase>(9u), 1u), "x0 z5 8");
  EXPECT_EQ(PlaceOfTheBall(SeenAfter<Staircase>(12u), 1u), "x1 z5 8");
  EXPECT_EQ(PlaceOfTheBall(SeenAfter<Staircase>(15u), 1u), "x1 z4 8");
  EXPECT_EQ(PlaceOfTheBall(SeenAfter<Staircase>(36u), 1u), "x7 z2 4");
}

/*!
 * Test that the ball at y 5 does what that at y 1 does, 20 steps ahead of it.
 */
TEST_F(StaircaseTest, LetsTwoBallsHopByTurns) {
  for (uint8_t step{0u}; step < 40u; step++) {
    std::string const far{PlaceOfTheBall(SeenAfter<Staircase>(step), 5u)};
    uint8_t const later{static_cast<uint8_t>(step + 20u)};
    EXPECT_EQ(far, PlaceOfTheBall(SeenAfter<Staircase>(later), 1u))
        << "step " << int{step};
  }
}

/*!
 * Test that it is not done after 1000 steps: it runs on and on.
 */
TEST_F(StaircaseTest, IsNeverDone) {
  Staircase effect;

  StepBy(effect, 1000u);

  EXPECT_FALSE(effect.IsDone());
}

/*!
 * Test that 10 steps in it draws the same on a frame with every voxel lit as on
 * a dark one.
 */
TEST_F(StaircaseTest, DarkensWhatTheFrameHeld) {
  Staircase effect;
  StepBy(effect, 10u);
  Frame dark;
  Frame lit;
  lit.SetVoxels();

  effect.Draw(dark);
  effect.Draw(lit);

  EXPECT_NE(CountLit(dark), 0u);
  EXPECT_EQ(CountDiffering(dark, lit), 0u);
}

/*!
 * Test that a step takes 50 ms where it is made with no time of its own.
 */
TEST_F(StaircaseTest, StepsEach50Milliseconds) {
  Staircase const effect;

  EXPECT_EQ(effect.GetMillisecondsPerStep(), 50u);
}

/*!
 * Test that a step takes the time it is made with.
 */
TEST_F(StaircaseTest, StepsEachTimeItIsMadeWith) {
  Staircase const effect{25u};

  EXPECT_EQ(effect.GetMillisecondsPerStep(), 25u);
}

}  // namespace
}  // namespace ledcube
