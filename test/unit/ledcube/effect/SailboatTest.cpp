// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/effect/Sailboat.h"

#include <gtest/gtest.h>
#include <stdint.h>

#include "ledcube/Frame.h"
#include "ledcube/animation/Animation.h"
#include "test/support/fixtures/unit/ledcube/effect/SailboatFixture.h"
#include "test/support/frames.h"
#include "test/support/stepping.h"

namespace ledcube {
namespace {

/*!
 * Test that Sailboat has the members a Player calls, of the types Animation.h
 * names, as the compiler checks.
 */
TEST_F(SailboatTest, MeetsTheContractOfAnAnimation) {
  static_assert(internal::IsAnimation<Sailboat>::value,
                "Sailboat is an animation a Player can play");
}

/*!
 * Test that the water is a surface: a voxel in each column of a side face, none
 * higher than layer 2, on each step of a round.
 */
TEST_F(SailboatTest, SailsOnASurfaceOfWater) {
  Sailboat effect;

  for (uint16_t step{0u}; step < 256u; step++) {
    Frame frame;
    effect.Draw(frame);
    EXPECT_EQ(CountLitAtY(frame, 0u), 8u) << "step " << step;
    for (uint8_t x{0u}; x < kLedsPerSide; x++) {
      EXPECT_NE(HighestAt(frame, x, 0u), 0u) << "step " << step;
      EXPECT_LE(HighestAt(frame, x, 0u), 3u) << "step " << step;
    }
    effect.Step();
  }
}

/*!
 * Test that a wave lifts the boat: at step 16, on the crest, the tip of its
 * sail is in the top layer, and at step 58, in the trough, 2 layers lower.
 */
TEST_F(SailboatTest, RisesWithTheWave) {
  EXPECT_EQ(LitLayers(SeenAfter<Sailboat>(16u)), 0xFFu);
  EXPECT_EQ(LitLayers(SeenAfter<Sailboat>(58u)), 0x3Fu);
}

/*!
 * Test that it pitches with the wave: on one flank, at step 37, its one end is
 * higher than the other, and on the other flank, at step 80, lower.
 */
TEST_F(SailboatTest, PitchesOnTheFlanksOfAWave) {
  Frame const rising{SeenAfter<Sailboat>(37u)};
  Frame const falling{SeenAfter<Sailboat>(80u)};

  EXPECT_GT(HighestAt(rising, 6u, 4u), HighestAt(rising, 1u, 4u));
  EXPECT_LT(HighestAt(falling, 6u, 4u), HighestAt(falling, 1u, 4u));
}

/*!
 * Test that the boat, 2 voxels wide, carries its sail on one of them alone, and
 * lies in the middle: no other column across is lit but by the water.
 */
TEST_F(SailboatTest, CarriesASail) {
  Frame const start{SeenAfter<Sailboat>(0u)};

  EXPECT_GT(CountLitAtY(start, 3u), CountLitAtY(start, 4u));
  EXPECT_GT(CountLitAtY(start, 4u), 8u);
  EXPECT_EQ(CountLitAtY(start, 2u), 8u);
  EXPECT_EQ(CountLitAtY(start, 5u), 8u);
}

/*!
 * Test that the waves run on, and show the start again after 256 steps.
 */
TEST_F(SailboatTest, RunsTheWavesOn) {
  Frame const start{SeenAfter<Sailboat>(0u)};

  EXPECT_NE(CountDiffering(start, SeenAfter<Sailboat>(11u)), 0u);
  EXPECT_EQ(CountDiffering(start, SeenAfter<Sailboat>(256u)), 0u);
}

/*!
 * Test that it is not done after 1000 steps: it runs on and on.
 */
TEST_F(SailboatTest, IsNeverDone) {
  Sailboat effect;

  StepBy(effect, 1000u);

  EXPECT_FALSE(effect.IsDone());
}

/*!
 * Test that 30 steps in it draws the same on a frame with every voxel lit as on
 * a dark one.
 */
TEST_F(SailboatTest, DarkensWhatTheFrameHeld) {
  Sailboat effect;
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
TEST_F(SailboatTest, StepsEach40Milliseconds) {
  Sailboat const effect;

  EXPECT_EQ(effect.GetMillisecondsPerStep(), 40u);
}

/*!
 * Test that a step takes the time it is made with.
 */
TEST_F(SailboatTest, StepsEachTimeItIsMadeWith) {
  Sailboat const effect{25u};

  EXPECT_EQ(effect.GetMillisecondsPerStep(), 25u);
}

}  // namespace
}  // namespace ledcube
