// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/effect/Ripples.h"

#include <gtest/gtest.h>

#include "ledcube/Frame.h"
#include "ledcube/animation/Animation.h"
#include "ledcube/effect/random.h"
#include "test/support/frames.h"
#include "test/support/stepping.h"

namespace ledcube {
namespace {

/*!
 * Test that Ripples has the members a Player calls, of the types
 * Animation.h names, as the compiler checks.
 */
TEST(RipplesTest, MeetsTheContractOfAnAnimation) {
  static_assert(internal::IsAnimation<Ripples>::kValue,
                "Ripples is an animation a Player can play");
}

/*!
 * Test that it starts dark, and that seeded with 1 a drop is in the top layer
 * after a step.
 */
TEST(RipplesTest, LetsADropFallAfterAStep) {
  SeedEffects(1u);
  Ripples effect;
  Frame before;
  Frame top;

  effect.Draw(before);
  effect.Step();
  effect.Draw(top);

  EXPECT_EQ(CountLit(before), 0u);
  EXPECT_EQ(CountLit(top), 1u);
  EXPECT_EQ(LitLayers(top), 0x80u);
}

/*!
 * Test that after 5 steps a second drop comes in while the first is at layer 3.
 */
TEST(RipplesTest, StartsTheNextDropFourStepsLater) {
  SeedEffects(1u);
  Ripples effect;
  StepBy(effect, 5u);
  Frame frame;

  effect.Draw(frame);

  EXPECT_EQ(CountLit(frame), 2u);
  EXPECT_EQ(LitLayers(frame), 0x88u);
}

/*!
 * Test that seeded with 1 the drop that lands in the bottom layer after 8 steps
 * is a ring about its place a step later, dark in the middle, and a wider one
 * after that.
 */
TEST(RipplesTest, SpreadsAsARingInTheBottomLayer) {
  SeedEffects(1u);
  Ripples effect;
  StepBy(effect, 8u);
  Frame landed;
  Frame ring;
  Frame wider;

  effect.Draw(landed);
  effect.Step();
  effect.Draw(ring);
  effect.Step();
  effect.Draw(wider);

  EXPECT_EQ(CountLitInLayer(landed, 0u), 1u);
  EXPECT_EQ(CountInBoth(landed, ring, 0u), 0u);
  EXPECT_GT(CountLitInLayer(ring, 0u), 1u);
  EXPECT_EQ(CountInBoth(ring, wider, 0u), 0u);
}

/*!
 * Test that the first drop comes in at the top again after 13 steps.
 */
TEST(RipplesTest, FallsAnew) {
  SeedEffects(1u);
  Ripples effect;
  StepBy(effect, 13u);
  Frame frame;

  effect.Draw(frame);

  EXPECT_EQ(CountLitInLayer(frame, 7u), 1u);
}

/*!
 * Test that it, which runs on and on, is never done: its end is the Playlist's
 * seconds.
 */
TEST(RipplesTest, IsNeverDone) {
  static_assert(!Ripples::IsDone(), "it runs on");
  EXPECT_FALSE(Ripples::IsDone());
}

/*!
 * Test that 5 steps in it draws the same on a frame with every voxel lit as on
 * a dark one.
 */
TEST(RipplesTest, DarkensTheFrameFirst) {
  Ripples effect;
  StepBy(effect, 5u);
  Frame dark;
  Frame lit;
  lit.SetVoxels();

  effect.Draw(dark);
  effect.Draw(lit);

  EXPECT_EQ(CountDiffering(dark, lit), 0u);
}

/*!
 * Test that a step takes 60 ms where it is made with no time of its own.
 */
TEST(RipplesTest, StepsEach60Milliseconds) {
  Ripples const effect;

  EXPECT_EQ(effect.GetMillisecondsPerStep(), 60u);
}

/*!
 * Test that a step takes the time it is made with.
 */
TEST(RipplesTest, StepsEachTimeItIsMadeWith) {
  Ripples const effect{25u};

  EXPECT_EQ(effect.GetMillisecondsPerStep(), 25u);
}

}  // namespace
}  // namespace ledcube
