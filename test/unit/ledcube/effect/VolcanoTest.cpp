// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/effect/Volcano.h"

#include <gtest/gtest.h>
#include <stdint.h>

#include "ledcube/Frame.h"
#include "ledcube/animation/Animation.h"
#include "ledcube/effect/random.h"
#include "test/support/fixtures/unit/ledcube/effect/VolcanoFixture.h"
#include "test/support/frames.h"
#include "test/support/stepping.h"

namespace ledcube {
namespace {

/*!
 * Test that Volcano has the members a Player calls, of the types Animation.h
 * names, as the compiler checks.
 */
TEST_F(VolcanoTest, MeetsTheContractOfAnAnimation) {
  static_assert(internal::IsAnimation<Volcano>::value,
                "Volcano is an animation a Player can play");
}

/*!
 * Test that it starts as the ridges of a mountain with a crater in layer 2: the
 * four corners of the ring of each layer below, and a voxel of smoke within the
 * crater.
 */
TEST_F(VolcanoTest, StartsAsAMountain) {
  Frame const frame{ShownAfter(0u)};

  EXPECT_EQ(CountLitInLayer(frame, 0u), 4u);
  EXPECT_EQ(CountLitInLayer(frame, 1u), 4u);
  EXPECT_EQ(CountLitInLayer(frame, 2u), 13u);
  EXPECT_EQ(LitLayers(frame), 0x07u);
}

/*!
 * Test that smoke rises out of the crater at first, a voxel up to layer 6,
 * while the mountain stands still.
 */
TEST_F(VolcanoTest, SmokesAtFirst) {
  EXPECT_EQ(LitLayers(ShownAfter(9u)), 0x47u);
  EXPECT_EQ(CountLitInLayer(ShownAfter(9u), 6u), 1u);
  EXPECT_EQ(CountLitInLayer(ShownAfter(26u), 0u), 4u);
}

/*!
 * Test that it quakes before it erupts: the mountain jumps up by a layer for
 * two steps in four, from step 28 on.
 */
TEST_F(VolcanoTest, QuakesBeforeItErupts) {
  EXPECT_EQ(CountLitInLayer(ShownAfter(28u), 0u), 4u);
  EXPECT_EQ(CountLitInLayer(ShownAfter(30u), 0u), 0u);
  EXPECT_EQ(CountLitInLayer(ShownAfter(30u), 1u), 4u);
  EXPECT_EQ(CountLitInLayer(ShownAfter(39u), 0u), 0u);
  EXPECT_EQ(CountLitInLayer(ShownAfter(40u), 0u), 4u);
}

/*!
 * Test that lava runs down the slopes layer by layer, until each is a whole
 * ring at the end of the eruption.
 */
TEST_F(VolcanoTest, CoversItsSlopesWithLava) {
  Frame const started{ShownAfter(46u)};
  Frame const covered{ShownAfter(139u)};

  EXPECT_GT(CountLitInLayer(started, 1u), 4u);
  EXPECT_EQ(CountLitInLayer(started, 0u), 4u);
  EXPECT_GE(CountLitInLayer(covered, 1u), 16u);
  EXPECT_GE(CountLitInLayer(covered, 0u), 20u);
}

/*!
 * Test that bombs fly up to the top layer and out to the walls while it erupts.
 */
TEST_F(VolcanoTest, ThrowsBombsOut) {
  Volcano effect;
  StepBy(effect, 40u);
  Frame everywhere;

  for (uint16_t step{40u}; step < 140u; step++) {
    effect.Step();
    Frame frame;
    effect.Draw(frame);
    AddLit(everywhere, frame);
  }

  EXPECT_NE(CountLitInLayer(everywhere, 7u), 0u);
  // Above the mountain, which reaches the walls in layer 0 alone.
  uint8_t const at_the_wall{static_cast<uint8_t>(CountLitAtX(everywhere, 0u) +
                                                 CountLitAtX(everywhere, 7u))};
  EXPECT_GT(at_the_wall, 16u);
}

/*!
 * Test that the slopes cool down from the top: halfway layer 1 shows its ridges
 * alone, layer 0 lava still, and at the end the mountain is as at the start.
 */
TEST_F(VolcanoTest, CoolsDownFromTheTop) {
  Frame const halfway{ShownAfter(162u)};
  Frame const end{ShownAfter(190u)};

  EXPECT_EQ(CountLitInLayer(halfway, 1u), 4u);
  EXPECT_GT(CountLitInLayer(halfway, 0u), 4u);
  EXPECT_EQ(CountLitInLayer(end, 0u), 4u);
  EXPECT_EQ(CountLitInLayer(end, 1u), 4u);
  EXPECT_EQ(LitLayers(end), 0x07u);
}

/*!
 * Test that it erupts another way with another chance.
 */
TEST_F(VolcanoTest, EruptsByChance) {
  Frame const one{ShownAfter(80u)};
  SeedEffects(2u);
  Frame const other{ShownAfter(80u)};

  EXPECT_NE(CountDiffering(one, other), 0u);
}

/*!
 * Test that it is done after 190 steps, 9.5 s, and not a step before, and that
 * a step more changes nothing.
 */
TEST_F(VolcanoTest, IsDoneAfter190Steps) {
  Volcano effect;

  StepBy(effect, 189u);
  EXPECT_FALSE(effect.IsDone());
  effect.Step();
  EXPECT_TRUE(effect.IsDone());
  effect.Step();
  EXPECT_TRUE(effect.IsDone());
}

/*!
 * Test that 50 steps in it draws the same on a frame with every voxel lit as on
 * a dark one.
 */
TEST_F(VolcanoTest, DarkensWhatTheFrameHeld) {
  Volcano effect;
  StepBy(effect, 50u);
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
TEST_F(VolcanoTest, StepsEach50Milliseconds) {
  Volcano const effect;

  EXPECT_EQ(effect.GetMillisecondsPerStep(), 50u);
}

/*!
 * Test that a step takes the time it is made with.
 */
TEST_F(VolcanoTest, StepsEachTimeItIsMadeWith) {
  Volcano const effect{25u};

  EXPECT_EQ(effect.GetMillisecondsPerStep(), 25u);
}

}  // namespace
}  // namespace ledcube
