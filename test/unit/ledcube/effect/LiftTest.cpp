// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/effect/Lift.h"

#include <gtest/gtest.h>
#include <stdint.h>

#include "ledcube/Frame.h"
#include "ledcube/animation/Animation.h"
#include "test/support/fixtures/unit/ledcube/effect/LiftFixture.h"
#include "test/support/frames.h"
#include "test/support/stepping.h"

namespace ledcube {
namespace {

/*!
 * Test that Lift has the members a Player calls, of the types Animation.h
 * names, as the compiler checks.
 */
TEST_F(LiftTest, MeetsTheContractOfAnAnimation) {
  static_assert(internal::IsAnimation<Lift>::value,
                "Lift is an animation a Player can play");
}

/*!
 * Test that the cabin goes over the three floors, in the layers 0, 3 and 6, and
 * down again: it stands at each for 48 steps and rides for 16.
 */
TEST_F(LiftTest, GoesFromFloorToFloor) {
  EXPECT_EQ(LayerOfTheLift(SeenAfter<Lift>(0u)), 0u);
  EXPECT_EQ(LayerOfTheLift(SeenAfter<Lift>(48u)), 0u);
  EXPECT_EQ(LayerOfTheLift(SeenAfter<Lift>(56u)), 2u);
  EXPECT_EQ(LayerOfTheLift(SeenAfter<Lift>(64u)), 3u);
  EXPECT_EQ(LayerOfTheLift(SeenAfter<Lift>(112u)), 3u);
  EXPECT_EQ(LayerOfTheLift(SeenAfter<Lift>(128u)), 6u);
  EXPECT_EQ(LayerOfTheLift(SeenAfter<Lift>(192u)), 3u);
  EXPECT_EQ(LayerOfTheLift(SeenAfter<Lift>(240u)), 3u);
  EXPECT_EQ(LayerOfTheLift(SeenAfter<Lift>(256u)), 0u);
}

/*!
 * Test that the door, of 2 voxels, is open from step 4 to 44 of a stop: with no
 * passenger in it, both are dark, and closed, both are lit.
 */
TEST_F(LiftTest, OpensItsDoor) {
  EXPECT_EQ(SeenAfter<Lift>(3u).GetVoxelsY(4u, 1u), 0x3Cu);
  EXPECT_EQ(SeenAfter<Lift>(4u).GetVoxelsY(4u, 1u), 0x24u);
  EXPECT_EQ(SeenAfter<Lift>(30u).GetVoxelsY(4u, 1u), 0x24u);
  EXPECT_EQ(SeenAfter<Lift>(43u).GetVoxelsY(4u, 1u), 0x24u);
  EXPECT_EQ(SeenAfter<Lift>(44u).GetVoxelsY(4u, 1u), 0x3Cu);
  EXPECT_EQ(SeenAfter<Lift>(56u).GetVoxelsY(4u, 3u), 0x3Cu);
}

/*!
 * Test that a passenger walks out and away before the next walks in.
 *
 * - At the start one stands in the cabin at y 4 and one waits at y 3, x 0.
 * - At step 16 the first has reached x 2, and at step 24 is gone.
 * - At step 34 the second has reached x 3, and at step 40 stands in the cabin.
 */
TEST_F(LiftTest, LetsThePassengersPass) {
  EXPECT_EQ(PassengersOnTheFloor(SeenAfter<Lift>(0u)), "0 -");
  EXPECT_EQ(PassengersOnTheFloor(SeenAfter<Lift>(16u)), "0 2");
  EXPECT_EQ(PassengersOnTheFloor(SeenAfter<Lift>(24u)), "0 -");
  EXPECT_EQ(PassengersOnTheFloor(SeenAfter<Lift>(34u)), "3 -");
  EXPECT_EQ(PassengersOnTheFloor(SeenAfter<Lift>(40u)), "- -");
  EXPECT_NE(SeenAfter<Lift>(0u).GetVoxel(5u, 4u, 1u), 0u);
  EXPECT_EQ(SeenAfter<Lift>(24u).GetVoxel(5u, 4u, 1u), 0u);
  EXPECT_NE(SeenAfter<Lift>(40u).GetVoxel(5u, 3u, 1u), 0u);
}

/*!
 * Test that who walks in at a floor rides along and walks out at the next: the
 * one at y 3 is in the cabin on the way and on the floor above at step 80.
 */
TEST_F(LiftTest, TakesThePassengerAlong) {
  EXPECT_NE(SeenAfter<Lift>(56u).GetVoxel(5u, 3u, 3u), 0u);
  EXPECT_NE(SeenAfter<Lift>(64u).GetVoxel(5u, 3u, 4u), 0u);
  EXPECT_NE(SeenAfter<Lift>(80u).GetVoxel(2u, 3u, 4u), 0u);
}

/*!
 * Test that the cabin hangs on its cable at x 6 up to the top of the cube.
 */
TEST_F(LiftTest, HangsOnItsCable) {
  EXPECT_EQ(SeenAfter<Lift>(0u).GetVoxelsZ(6u, 3u), 0xFFu);
  EXPECT_EQ(SeenAfter<Lift>(64u).GetVoxelsZ(6u, 3u), 0xF8u);
  EXPECT_EQ(SeenAfter<Lift>(128u).GetVoxelsZ(6u, 3u), 0xC0u);
}

/*!
 * Test that the outline of a floor, 4 x 4 voxels, lies in the layers 0, 3 and 6
 * beside the cabin.
 */
TEST_F(LiftTest, HasThreeFloors) {
  Frame const frame{SeenAfter<Lift>(30u)};

  for (uint8_t const z : {uint8_t{3u}, uint8_t{6u}}) {
    EXPECT_EQ(frame.GetVoxelsX(2u, z), 0x0Fu) << "z " << int{z};
    EXPECT_EQ(frame.GetVoxelsX(4u, z), 0x09u) << "z " << int{z};
    EXPECT_EQ(frame.GetVoxelsX(5u, z), 0x0Fu) << "z " << int{z};
  }
  EXPECT_EQ(frame.GetVoxelsX(2u, 0u), 0xFFu);
}

/*!
 * Test that it is not done after 1000 steps: it runs on and on.
 */
TEST_F(LiftTest, IsNeverDone) {
  Lift effect;

  StepBy(effect, 1000u);

  EXPECT_FALSE(effect.IsDone());
}

/*!
 * Test that 20 steps in it draws the same on a frame with every voxel lit as on
 * a dark one.
 */
TEST_F(LiftTest, DarkensWhatTheFrameHeld) {
  Lift effect;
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
 * Test that a step takes 50 ms where it is made with no time of its own.
 */
TEST_F(LiftTest, StepsEach50Milliseconds) {
  Lift const effect;

  EXPECT_EQ(effect.GetMillisecondsPerStep(), 50u);
}

/*!
 * Test that a step takes the time it is made with.
 */
TEST_F(LiftTest, StepsEachTimeItIsMadeWith) {
  Lift const effect{25u};

  EXPECT_EQ(effect.GetMillisecondsPerStep(), 25u);
}

}  // namespace
}  // namespace ledcube
