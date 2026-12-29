// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/effect/Helicopter.h"

#include <gtest/gtest.h>
#include <stdint.h>

#include "ledcube/Frame.h"
#include "ledcube/animation/Animation.h"
#include "test/support/fixtures/unit/ledcube/effect/HelicopterFixture.h"
#include "test/support/frames.h"
#include "test/support/stepping.h"

namespace ledcube {
namespace {

/*!
 * Test that Helicopter has the members a Player calls, of the types Animation.h
 * names, as the compiler checks.
 */
TEST_F(HelicopterTest, MeetsTheContractOfAnAnimation) {
  static_assert(internal::IsAnimation<Helicopter>::value,
                "Helicopter is an animation a Player can play");
}

/*!
 * Test that it climbs by 4 voxels and lands again.
 *
 * - It stands on the floor while the rotor gathers speed, for 48 steps, and is
 *   seen to leave it 6 steps later.
 * - It is in layer 4 from step 96 to 160.
 * - It is seen to touch the floor at step 203, and stands there from 208 on.
 */
TEST_F(HelicopterTest, TakesOffAndLands) {
  EXPECT_EQ(LayerOfTheCabin(SeenAfter<Helicopter>(0u)), 0u);
  EXPECT_EQ(LayerOfTheCabin(SeenAfter<Helicopter>(48u)), 0u);
  EXPECT_EQ(LayerOfTheCabin(SeenAfter<Helicopter>(53u)), 0u);
  EXPECT_EQ(LayerOfTheCabin(SeenAfter<Helicopter>(54u)), 1u);
  EXPECT_EQ(LayerOfTheCabin(SeenAfter<Helicopter>(72u)), 2u);
  EXPECT_EQ(LayerOfTheCabin(SeenAfter<Helicopter>(96u)), 4u);
  EXPECT_EQ(LayerOfTheCabin(SeenAfter<Helicopter>(160u)), 4u);
  EXPECT_EQ(LayerOfTheCabin(SeenAfter<Helicopter>(184u)), 2u);
  EXPECT_EQ(LayerOfTheCabin(SeenAfter<Helicopter>(202u)), 1u);
  EXPECT_EQ(LayerOfTheCabin(SeenAfter<Helicopter>(203u)), 0u);
  EXPECT_EQ(LayerOfTheCabin(SeenAfter<Helicopter>(208u)), 0u);
}

/*!
 * Test that its rotor starts slowly, turns on on each step of the flight, and
 * runs down again: of 12 steps, it is seen to turn on
 *
 * - three times at the start,
 * - all while it climbs, hovers and sinks,
 * - three times at the end.
 */
TEST_F(HelicopterTest, SpinsItsRotorUpAndDown) {
  EXPECT_EQ(TurnsOfTheRotor(0u), 3u);
  EXPECT_EQ(TurnsOfTheRotor(48u), 12u);
  EXPECT_EQ(TurnsOfTheRotor(120u), 12u);
  EXPECT_EQ(TurnsOfTheRotor(190u), 12u);
  EXPECT_EQ(TurnsOfTheRotor(244u), 3u);
}

/*!
 * Test that it turns once about itself while it hovers, from step 96 to 160:
 * the fin at the end of its tail is at x 7, then at y 7, x 0 and y 0, and at x
 * 7 again.
 */
TEST_F(HelicopterTest, TurnsWhileItHovers) {
  EXPECT_NE(RowsOfTheFin(SeenAfter<Helicopter>(96u)).at_x_7, 0u);
  EXPECT_NE(RowsOfTheFin(SeenAfter<Helicopter>(112u)).at_y_7, 0u);
  EXPECT_NE(RowsOfTheFin(SeenAfter<Helicopter>(128u)).at_x_0, 0u);
  EXPECT_NE(RowsOfTheFin(SeenAfter<Helicopter>(144u)).at_y_0, 0u);
  EXPECT_NE(RowsOfTheFin(SeenAfter<Helicopter>(160u)).at_x_7, 0u);
  EXPECT_EQ(RowsOfTheFin(SeenAfter<Helicopter>(128u)).at_x_7, 0u);
}

/*!
 * Test that it is not done after 1000 steps: it runs on and on.
 */
TEST_F(HelicopterTest, IsNeverDone) {
  Helicopter effect;

  StepBy(effect, 1000u);

  EXPECT_FALSE(effect.IsDone());
}

/*!
 * Test that 70 steps in it draws the same on a frame with every voxel lit as on
 * a dark one.
 */
TEST_F(HelicopterTest, DarkensWhatTheFrameHeld) {
  Helicopter effect;
  StepBy(effect, 70u);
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
TEST_F(HelicopterTest, StepsEach40Milliseconds) {
  Helicopter const effect;

  EXPECT_EQ(effect.GetMillisecondsPerStep(), 40u);
}

/*!
 * Test that a step takes the time it is made with.
 */
TEST_F(HelicopterTest, StepsEachTimeItIsMadeWith) {
  Helicopter const effect{25u};

  EXPECT_EQ(effect.GetMillisecondsPerStep(), 25u);
}

}  // namespace
}  // namespace ledcube
