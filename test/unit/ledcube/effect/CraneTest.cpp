// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/effect/Crane.h"

#include <gtest/gtest.h>
#include <stdint.h>

#include "ledcube/Frame.h"
#include "ledcube/animation/Animation.h"
#include "test/support/fixtures/unit/ledcube/effect/CraneFixture.h"
#include "test/support/frames.h"
#include "test/support/stepping.h"

namespace ledcube {
namespace {

/*!
 * Test that Crane has the members a Player calls, of the types Animation.h
 * names, as the compiler checks.
 */
TEST_F(CraneTest, MeetsTheContractOfAnAnimation) {
  static_assert(internal::IsAnimation<Crane>::value,
                "Crane is an animation a Player can play");
}

/*!
 * Test that the load lies on the floor at the start, hangs in the layers 3 and
 * 4 at step 40, and is on the floor again from step 176 until the end of the
 * move.
 */
TEST_F(CraneTest, LiftsTheLoadAndSetsItDown) {
  EXPECT_EQ(LowestLayerOfTheLoad(SeenAfter<Crane>(0u)), 0u);
  EXPECT_EQ(LowestLayerOfTheLoad(SeenAfter<Crane>(20u)), 2u);
  EXPECT_EQ(LowestLayerOfTheLoad(SeenAfter<Crane>(40u)), 3u);
  EXPECT_EQ(LowestLayerOfTheLoad(SeenAfter<Crane>(136u)), 3u);
  EXPECT_EQ(LowestLayerOfTheLoad(SeenAfter<Crane>(176u)), 0u);
  EXPECT_EQ(LowestLayerOfTheLoad(SeenAfter<Crane>(191u)), 0u);
}

/*!
 * Test that it turns with the load lifted alone: the picture of the jib stays
 * while the load is lifted or set down, and changes in between.
 */
TEST_F(CraneTest, TurnsWithTheLoadLifted) {
  Frame const start{SeenAfter<Crane>(0u)};
  Frame const lifted{SeenAfter<Crane>(40u)};
  Frame const turned{SeenAfter<Crane>(136u)};
  Frame const down{SeenAfter<Crane>(191u)};

  EXPECT_EQ(CountInBoth(start, lifted, 6u), CountLitInLayer(start, 6u));
  EXPECT_NE(CountInBoth(lifted, turned, 6u), CountLitInLayer(lifted, 6u));
  EXPECT_EQ(CountInBoth(turned, down, 6u), CountLitInLayer(turned, 6u));
}

/*!
 * Test that the load, 2 x 2 x 2 voxels, hangs on a rope down from the jib,
 * clear of the mast, on each step of 8 moves: each layer from the load up to
 * the jib is lit beside the mast, at one place from the load's floor to the
 * jib.
 */
TEST_F(CraneTest, HangsTheLoadOnARope) {
  Crane effect;

  for (uint16_t step{0u}; step < 1536u; step++) {
    Frame frame;
    effect.Draw(frame);
    uint8_t const lowest{LowestLayerOfTheLoad(frame)};
    EXPECT_EQ(CountBesideTheMast(frame, lowest), 4u) << "step " << step;
    for (uint8_t z{static_cast<uint8_t>(lowest + 2u)}; z < 6u; z++) {
      EXPECT_EQ(CountBesideTheMast(frame, z), 1u) << "step " << step;
    }
    EXPECT_TRUE(HangsStraightFromTheJib(frame, lowest)) << "step " << step;
    effect.Step();
  }
}

/*!
 * Test that it sets the load down at another place after each of 7 moves, 192
 * steps each, and after the 8th at the first one again.
 */
TEST_F(CraneTest, TakesTheLoadToEightPlaces) {
  Frame const start{SeenAfter<Crane>(0u)};
  Crane effect;

  for (uint8_t move{1u}; move < 8u; move++) {
    StepBy(effect, 192u);
    Frame frame;
    effect.Draw(frame);
    EXPECT_NE(CountDiffering(start, frame), 0u) << "move " << int{move};
  }

  EXPECT_EQ(CountDiffering(start, SeenAfter<Crane>(1536u)), 0u);
}

/*!
 * Test that the mast stands, one of its two columns up to the top of the cube.
 */
TEST_F(CraneTest, StandsOnItsMast) {
  Frame const start{SeenAfter<Crane>(0u)};

  EXPECT_EQ(GlyphColumnAt(start, 3u, 3u), 0xFFu);
  EXPECT_EQ(GlyphColumnAt(start, 4u, 4u), 0xFEu);
}

/*!
 * Test that the jib reaches over the mast to its short end: at the start it
 * lies at y 4 from x 2, behind the mast, to the face at x 7.
 */
TEST_F(CraneTest, HasAShortEndBehindTheMast) {
  EXPECT_EQ(SeenAfter<Crane>(0u).GetVoxelsX(4u, 6u), 0xFCu);
}

/*!
 * Test that it is not done after 1000 steps: it runs on and on.
 */
TEST_F(CraneTest, IsNeverDone) {
  Crane effect;

  StepBy(effect, 1000u);

  EXPECT_FALSE(effect.IsDone());
}

/*!
 * Test that 60 steps in it draws the same on a frame with every voxel lit as on
 * a dark one.
 */
TEST_F(CraneTest, DarkensWhatTheFrameHeld) {
  Crane effect;
  StepBy(effect, 60u);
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
TEST_F(CraneTest, StepsEach40Milliseconds) {
  Crane const effect;

  EXPECT_EQ(effect.GetMillisecondsPerStep(), 40u);
}

/*!
 * Test that a step takes the time it is made with.
 */
TEST_F(CraneTest, StepsEachTimeItIsMadeWith) {
  Crane const effect{25u};

  EXPECT_EQ(effect.GetMillisecondsPerStep(), 25u);
}

}  // namespace
}  // namespace ledcube
