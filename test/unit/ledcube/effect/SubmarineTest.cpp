// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/effect/Submarine.h"

#include <gtest/gtest.h>
#include <stdint.h>

#include "ledcube/Frame.h"
#include "ledcube/animation/Animation.h"
#include "test/support/fixtures/unit/ledcube/effect/SubmarineFixture.h"
#include "test/support/frames.h"
#include "test/support/stepping.h"

namespace ledcube {
namespace {

/*!
 * Test that Submarine has the members a Player calls, of the types Animation.h
 * names, as the compiler checks.
 */
TEST_F(SubmarineTest, MeetsTheContractOfAnAnimation) {
  static_assert(internal::IsAnimation<Submarine>::value,
                "Submarine is an animation a Player can play");
}

/*!
 * Test that it dives and comes up in two parts.
 *
 * - It lies in layer 4 for 64 steps, and is seen to sink 7 steps later.
 * - It runs in layer 0 from step 112 to 152.
 * - It stays in layer 2 from step 176 to 232, and is in layer 4 again at step
 *   250.
 */
TEST_F(SubmarineTest, DivesAndSurfaces) {
  EXPECT_EQ(LayerOfTheHull(SeenAfter<Submarine>(0u)), 4u);
  EXPECT_EQ(LayerOfTheHull(SeenAfter<Submarine>(70u)), 4u);
  EXPECT_EQ(LayerOfTheHull(SeenAfter<Submarine>(71u)), 3u);
  EXPECT_EQ(LayerOfTheHull(SeenAfter<Submarine>(112u)), 0u);
  EXPECT_EQ(LayerOfTheHull(SeenAfter<Submarine>(152u)), 0u);
  EXPECT_EQ(LayerOfTheHull(SeenAfter<Submarine>(176u)), 2u);
  EXPECT_EQ(LayerOfTheHull(SeenAfter<Submarine>(232u)), 2u);
  EXPECT_EQ(LayerOfTheHull(SeenAfter<Submarine>(249u)), 3u);
  EXPECT_EQ(LayerOfTheHull(SeenAfter<Submarine>(250u)), 4u);
}

/*!
 * Test that the periscope goes out from its tower in layer 4 by a voxel each 4
 * steps from step 176 on, up to the top of the cube, and in again from step 220
 * on.
 */
TEST_F(SubmarineTest, PutsOutItsPeriscope) {
  EXPECT_EQ(LengthOfThePeriscope(SeenAfter<Submarine>(179u)), 0u);
  EXPECT_EQ(LengthOfThePeriscope(SeenAfter<Submarine>(180u)), 1u);
  EXPECT_EQ(LengthOfThePeriscope(SeenAfter<Submarine>(184u)), 2u);
  EXPECT_EQ(LengthOfThePeriscope(SeenAfter<Submarine>(188u)), 3u);
  EXPECT_EQ(LengthOfThePeriscope(SeenAfter<Submarine>(220u)), 3u);
  EXPECT_EQ(LengthOfThePeriscope(SeenAfter<Submarine>(224u)), 2u);
  EXPECT_EQ(LengthOfThePeriscope(SeenAfter<Submarine>(232u)), 0u);
}

/*!
 * Test that the periscope looks ahead, astern and to both sides, 8 steps each,
 * from step 188 to 220 and not beyond.
 */
TEST_F(SubmarineTest, LooksEachWay) {
  EXPECT_EQ(CountLitInLayer(SeenAfter<Submarine>(187u), 7u), 0u);
  EXPECT_NE(SeenAfter<Submarine>(188u).GetVoxel(5u, 3u, 7u), 0u);
  EXPECT_NE(SeenAfter<Submarine>(196u).GetVoxel(3u, 3u, 7u), 0u);
  EXPECT_NE(SeenAfter<Submarine>(204u).GetVoxel(4u, 4u, 7u), 0u);
  EXPECT_NE(SeenAfter<Submarine>(212u).GetVoxel(4u, 2u, 7u), 0u);
  EXPECT_NE(SeenAfter<Submarine>(219u).GetVoxel(4u, 2u, 7u), 0u);
  EXPECT_EQ(CountLitInLayer(SeenAfter<Submarine>(220u), 7u), 1u);
}

/*!
 * Test that the waves lie in layer 5 along both sides and drift astern, by a
 * voxel each 4 steps.
 */
TEST_F(SubmarineTest, LetsTheWaterDriftPast) {
  for (uint8_t const y : {uint8_t{0u}, uint8_t{7u}}) {
    EXPECT_EQ(SeenAfter<Submarine>(0u).GetVoxelsX(y, 5u), 0xEEu);
    EXPECT_EQ(SeenAfter<Submarine>(3u).GetVoxelsX(y, 5u), 0xEEu);
    EXPECT_EQ(SeenAfter<Submarine>(4u).GetVoxelsX(y, 5u), 0x77u);
    EXPECT_EQ(SeenAfter<Submarine>(8u).GetVoxelsX(y, 5u), 0xBBu);
  }
}

/*!
 * Test that the screw at its stern, at x 0, makes a quarter turn each 2 steps:
 * its two blades stand upon one diagonal, then on the other.
 */
TEST_F(SubmarineTest, TurnsItsScrew) {
  Frame const start{SeenAfter<Submarine>(0u)};
  Frame const later{SeenAfter<Submarine>(2u)};

  EXPECT_EQ(start.GetVoxelsY(0u, 4u), 0x08u);
  EXPECT_EQ(start.GetVoxelsY(0u, 5u), 0x10u);
  EXPECT_EQ(later.GetVoxelsY(0u, 4u), 0x10u);
  EXPECT_EQ(later.GetVoxelsY(0u, 5u), 0x08u);
  EXPECT_EQ(CountDiffering(start, SeenAfter<Submarine>(1u)), 0u);
}

/*!
 * Test that it is back at its start after 256 steps.
 */
TEST_F(SubmarineTest, StartsAnewAfterADive) {
  EXPECT_EQ(
      CountDiffering(SeenAfter<Submarine>(0u), SeenAfter<Submarine>(256u)), 0u);
}

/*!
 * Test that it is not done after 1000 steps: it runs on and on.
 */
TEST_F(SubmarineTest, IsNeverDone) {
  Submarine effect;

  StepBy(effect, 1000u);

  EXPECT_FALSE(effect.IsDone());
}

/*!
 * Test that 130 steps in it draws the same on a frame with every voxel lit as
 * on a dark one.
 */
TEST_F(SubmarineTest, DarkensWhatTheFrameHeld) {
  Submarine effect;
  StepBy(effect, 130u);
  Frame dark;
  Frame lit;
  lit.SetVoxels();

  effect.Draw(dark);
  effect.Draw(lit);

  EXPECT_NE(CountLit(dark), 0u);
  EXPECT_EQ(CountDiffering(dark, lit), 0u);
}

/*!
 * Test that a step takes 60 ms where it is made with no time of its own.
 */
TEST_F(SubmarineTest, StepsEach60Milliseconds) {
  Submarine const effect;

  EXPECT_EQ(effect.GetMillisecondsPerStep(), 60u);
}

/*!
 * Test that a step takes the time it is made with.
 */
TEST_F(SubmarineTest, StepsEachTimeItIsMadeWith) {
  Submarine const effect{25u};

  EXPECT_EQ(effect.GetMillisecondsPerStep(), 25u);
}

}  // namespace
}  // namespace ledcube
