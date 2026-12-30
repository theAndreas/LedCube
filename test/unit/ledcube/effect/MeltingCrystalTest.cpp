// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/effect/MeltingCrystal.h"

#include <gtest/gtest.h>
#include <stdint.h>

#include "ledcube/Frame.h"
#include "ledcube/animation/Animation.h"
#include "test/support/fixtures/unit/ledcube/effect/MeltingCrystalFixture.h"
#include "test/support/frames.h"
#include "test/support/stepping.h"

namespace ledcube {
namespace {

/*!
 * Test that MeltingCrystal has the members a Player calls, of the types
 * Animation.h names, as the compiler checks.
 */
TEST_F(MeltingCrystalTest, MeetsTheContractOfAnAnimation) {
  static_assert(internal::IsAnimation<MeltingCrystal>::value,
                "MeltingCrystal is an animation a Player can play");
}

/*!
 * Test that it is dark until the first step, and then a crystal of 4 x 4 atoms
 * in each of the layers 0, 2 and 4, a voxel free between them.
 */
TEST_F(MeltingCrystalTest, StartsAsACrystal) {
  EXPECT_EQ(CountLit(SeenFromTheSeed(0u)), 0u);

  Frame const crystal{SeenFromTheSeed(1u)};

  EXPECT_EQ(CountLit(crystal), 48u);
  EXPECT_EQ(LitLayers(crystal), 0x15u);
  EXPECT_EQ(crystal.GetVoxelsX(0u, 0u), 0x55u);
  EXPECT_EQ(crystal.GetVoxelsX(6u, 4u), 0x55u);
  EXPECT_EQ(crystal.GetVoxelsX(1u, 0u), 0u);
}

/*!
 * Test that the crystal is still for 24 steps and trembles then, more after 60
 * steps than after 40, with none of its atoms farther than a voxel away: no
 * layer above 5 is lit.
 */
TEST_F(MeltingCrystalTest, TremblesAsItIsHeated) {
  Frame const crystal{SeenFromTheSeed(1u)};

  EXPECT_EQ(CountDiffering(crystal, SeenFromTheSeed(24u)), 0u);
  EXPECT_NE(CountDiffering(crystal, SeenFromTheSeed(40u)), 0u);
  EXPECT_GT(CountDiffering(crystal, SeenFromTheSeed(60u)),
            CountDiffering(crystal, SeenFromTheSeed(40u)));
  EXPECT_EQ(CountLitInLayer(SeenFromTheSeed(60u), 6u), 0u);
  EXPECT_EQ(CountLitInLayer(SeenFromTheSeed(60u), 7u), 0u);
}

/*!
 * Test that it melts from the top: after 90 steps, when 27 of its atoms have,
 * layer 4 is dark but the lowest one is not, and after 143 steps all is in the
 * two layers of the liquid, which drifts on.
 */
TEST_F(MeltingCrystalTest, Melts) {
  Frame const liquid{SeenFromTheSeed(143u)};

  EXPECT_EQ(CountLitInLayer(SeenFromTheSeed(90u), 4u), 0u);
  EXPECT_NE(CountLitInLayer(SeenFromTheSeed(90u), 2u), 0u);
  EXPECT_EQ(LitLayers(liquid), 0x03u);
  EXPECT_NE(CountDiffering(liquid, SeenFromTheSeed(142u)), 0u);
}

/*!
 * Test that it boils away: after 239 steps it is spread over every layer, some
 * of it in the upper half.
 */
TEST_F(MeltingCrystalTest, BoilsAway) {
  Frame const gas{SeenFromTheSeed(239u)};

  EXPECT_EQ(LitLayers(gas), 0xFFu);
  EXPECT_GT(CountLit(gas), 32u);
}

/*!
 * Test that it falls back when it is cooled: after 319 steps, all of it is in
 * the two layers of the liquid again.
 */
TEST_F(MeltingCrystalTest, Condenses) {
  EXPECT_EQ(LitLayers(SeenFromTheSeed(319u)), 0x03u);
}

/*!
 * Test that it freezes from the floor: after 345 steps, the lowest layer of the
 * crystal has its 16 atoms in their places and the highest is dark, and after
 * 376 it is the crystal it was.
 */
TEST_F(MeltingCrystalTest, FreezesAgain) {
  Frame const crystal{SeenFromTheSeed(1u)};
  Frame const freezing{SeenFromTheSeed(345u)};

  EXPECT_EQ(CountInBoth(crystal, freezing, 0u), 16u);
  EXPECT_EQ(CountLitInLayer(freezing, 4u), 0u);
  EXPECT_EQ(CountDiffering(crystal, SeenFromTheSeed(376u)), 0u);
}

/*!
 * Test that the next round begins after 384 steps as the first did, still, and
 * that it melts again.
 */
TEST_F(MeltingCrystalTest, StartsAnew) {
  Frame const crystal{SeenFromTheSeed(1u)};

  EXPECT_EQ(CountDiffering(crystal, SeenFromTheSeed(385u)), 0u);
  EXPECT_EQ(CountDiffering(crystal, SeenFromTheSeed(408u)), 0u);
  EXPECT_EQ(LitLayers(SeenFromTheSeed(527u)), 0x03u);
}

/*!
 * Test that it is not done after 1000 steps: it runs on and on.
 */
TEST_F(MeltingCrystalTest, IsNeverDone) {
  MeltingCrystal effect;

  StepBy(effect, 1000u);

  EXPECT_FALSE(effect.IsDone());
}

/*!
 * Test that 200 steps in it draws the same on a frame with every voxel lit as
 * on a dark one.
 */
TEST_F(MeltingCrystalTest, DarkensWhatTheFrameHeld) {
  MeltingCrystal effect;
  StepBy(effect, 200u);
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
TEST_F(MeltingCrystalTest, StepsEach50Milliseconds) {
  MeltingCrystal const effect;

  EXPECT_EQ(effect.GetMillisecondsPerStep(), 50u);
}

/*!
 * Test that a step takes the time it is made with.
 */
TEST_F(MeltingCrystalTest, StepsEachTimeItIsMadeWith) {
  MeltingCrystal const effect{25u};

  EXPECT_EQ(effect.GetMillisecondsPerStep(), 25u);
}

}  // namespace
}  // namespace ledcube
