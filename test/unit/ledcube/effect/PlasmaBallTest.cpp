// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/effect/PlasmaBall.h"

#include <gtest/gtest.h>
#include <stdint.h>

#include "ledcube/Frame.h"
#include "ledcube/animation/Animation.h"
#include "test/support/fixtures/unit/ledcube/effect/PlasmaBallFixture.h"
#include "test/support/frames.h"
#include "test/support/stepping.h"

namespace ledcube {
namespace {

/*!
 * Test that PlasmaBall has the members a Player calls, of the types
 * Animation.h names, as the compiler checks.
 */
TEST_F(PlasmaBallTest, MeetsTheContractOfAnAnimation) {
  static_assert(internal::IsAnimation<PlasmaBall>::value,
                "PlasmaBall is an animation a Player can play");
}

/*!
 * Test that the core alone is lit until the first step, the 2 x 2 x 2 voxels in
 * the middle of the cube, and that it stays lit.
 */
TEST_F(PlasmaBallTest, HasACoreInTheMiddle) {
  Frame const core{SeenFromTheSeed(0u)};

  EXPECT_EQ(CountLit(core), 8u);
  EXPECT_EQ(core.GetVoxelsX(3u, 3u), 0x18u);
  EXPECT_EQ(core.GetVoxelsX(4u, 4u), 0x18u);
  EXPECT_EQ(CountInBoth(core, SeenFromTheSeed(50u), 3u), 4u);
  EXPECT_EQ(CountInBoth(core, SeenFromTheSeed(50u), 4u), 4u);
}

/*!
 * Test that its bolts reach the hull at the first step: more than the core is
 * lit, and some of it on the faces of the cube.
 */
TEST_F(PlasmaBallTest, StrikesFromTheCore) {
  Frame const struck{SeenFromTheSeed(1u)};

  EXPECT_GT(CountLit(struck), 8u);
  EXPECT_NE(CountOnTheFaces(struck), 0u);
}

/*!
 * Test that a bolt glows where it meets the hull, to both sides of its end:
 * with seed 1, one meets it at x 7 in layer 4 at the first step, and lights the
 * voxels at y 2 and 3 there.
 */
TEST_F(PlasmaBallTest, GlowsWhereABoltMeetsTheHull) {
  EXPECT_EQ(SeenFromTheSeed(1u).GetVoxelsY(7u, 4u), 0x0Cu);
}

/*!
 * Test that a bolt goes out and strikes elsewhere: with seed 1, no layer above
 * 5 is lit after 6 steps, and layer 7 is after 7, though a bolt that wanders
 * climbs by a layer in a step at most.
 */
TEST_F(PlasmaBallTest, StrikesElsewhere) {
  EXPECT_EQ(LitLayers(SeenFromTheSeed(6u)), 0x3Eu);
  EXPECT_EQ(LitLayers(SeenFromTheSeed(7u)), 0xFEu);
}

/*!
 * Test that the bolts crackle: no step looks like the one before.
 */
TEST_F(PlasmaBallTest, CracklesAtEveryStep) {
  EXPECT_NE(CountDiffering(SeenFromTheSeed(10u), SeenFromTheSeed(11u)), 0u);
  EXPECT_NE(CountDiffering(SeenFromTheSeed(11u), SeenFromTheSeed(12u)), 0u);
  EXPECT_NE(CountDiffering(SeenFromTheSeed(12u), SeenFromTheSeed(13u)), 0u);
}

/*!
 * Test that the bolts reach every part of the hull but its corners over 500
 * steps, the lowest and the highest layer among them: each layer is lit, but
 * none of the 8 corners of the cube.
 */
TEST_F(PlasmaBallTest, WandersAlongTheHull) {
  Frame const seen{SeenWithin500Steps()};

  EXPECT_EQ(LitLayers(seen), 0xFFu);
  EXPECT_EQ(LitPlanesAlongX(seen), 0xFFu);
  EXPECT_EQ(CountCornersLit(seen), 0u);
}

/*!
 * Test that it is not done after 1000 steps: it runs on and on.
 */
TEST_F(PlasmaBallTest, IsNeverDone) {
  PlasmaBall effect;

  StepBy(effect, 1000u);

  EXPECT_FALSE(effect.IsDone());
}

/*!
 * Test that 30 steps in it draws the same on a frame with every voxel lit as
 * on a dark one.
 */
TEST_F(PlasmaBallTest, DarkensWhatTheFrameHeld) {
  PlasmaBall effect;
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
 * Test that a step takes 60 ms where it is made with no time of its own.
 */
TEST_F(PlasmaBallTest, StepsEach60Milliseconds) {
  PlasmaBall const effect;

  EXPECT_EQ(effect.GetMillisecondsPerStep(), 60u);
}

/*!
 * Test that a step takes the time it is made with.
 */
TEST_F(PlasmaBallTest, StepsEachTimeItIsMadeWith) {
  PlasmaBall const effect{25u};

  EXPECT_EQ(effect.GetMillisecondsPerStep(), 25u);
}

}  // namespace
}  // namespace ledcube
