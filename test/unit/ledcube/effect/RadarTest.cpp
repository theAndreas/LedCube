// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/effect/Radar.h"

#include <gtest/gtest.h>
#include <stdint.h>

#include "ledcube/Frame.h"
#include "ledcube/animation/Animation.h"
#include "test/support/fixtures/unit/ledcube/effect/RadarFixture.h"
#include "test/support/frames.h"
#include "test/support/stepping.h"

namespace ledcube {
namespace {

/*!
 * Test that Radar has the members a Player calls, of the types Animation.h
 * names, as the compiler checks.
 */
TEST_F(RadarTest, MeetsTheContractOfAnAnimation) {
  static_assert(internal::IsAnimation<Radar>::value,
                "Radar is an animation a Player can play");
}

/*!
 * Test that a target glows from the angle at which the beam hits it to 95
 * beyond, and neither one before nor 96 beyond.
 */
TEST_F(RadarTest, LetsATargetGlowOnceHit) {
  EXPECT_FALSE(internal::IsGlowing(kHitAt100, 99u));
  EXPECT_TRUE(internal::IsGlowing(kHitAt100, 100u));
  EXPECT_TRUE(internal::IsGlowing(kHitAt100, 195u));
  EXPECT_FALSE(internal::IsGlowing(kHitAt100, 196u));
}

/*!
 * Test that a target has gone out only in the step of 4 that ends its glow: not
 * while it glows, and not once it was dark before.
 */
TEST_F(RadarTest, TellsTheStepATargetGoesOutIn) {
  EXPECT_FALSE(internal::HasGoneOut(kHitAt100, 195u));
  EXPECT_TRUE(internal::HasGoneOut(kHitAt100, 196u));
  EXPECT_TRUE(internal::HasGoneOut(kHitAt100, 199u));
  EXPECT_FALSE(internal::HasGoneOut(kHitAt100, 200u));
}

/*!
 * Test that no target drawn anew glows before the beam hits it, wherever the
 * beam is: at 0, and at 200, from where the angle ahead wraps around.
 */
TEST_F(RadarTest, DrawsATargetAheadOfTheBeam) {
  EXPECT_EQ(CountGlowingOf1000(0u), 0u);
  EXPECT_EQ(CountGlowingOf1000(200u), 0u);
}

/*!
 * Test that before the first step the beam alone is lit: the four voxels from
 * the axis to the wall at x 7, in each layer.
 */
TEST_F(RadarTest, StartsWithTheBeamAlone) {
  Radar const effect;
  Frame frame;

  effect.Draw(frame);

  EXPECT_EQ(CountLit(frame), 32u);
  EXPECT_EQ(frame.GetVoxelsX(4u, 0u), 0xF0u);
  EXPECT_EQ(frame.GetVoxelsX(4u, 7u), 0xF0u);
}

/*!
 * Test that after a quarter turn, 16 steps, the beam reaches to the wall at y
 * 7, and that targets it has passed glow beside it.
 */
TEST_F(RadarTest, LeavesTheTargetsItHitGlowing) {
  Radar effect;
  Frame frame;

  StepBy(effect, 16u);
  effect.Draw(frame);

  EXPECT_EQ(frame.GetVoxelsY(4u, 0u), 0xF0u);
  EXPECT_EQ(frame.GetVoxelsY(4u, 7u), 0xF0u);
  EXPECT_GT(CountLit(frame), 32u);
  EXPECT_LE(CountLit(frame), 42u);
}

/*!
 * Test that targets come anew: a turn later, 64 steps, with the beam at the
 * same place, other ones glow.
 */
TEST_F(RadarTest, PutsOtherTargetsForThoseThatWentOut) {
  Radar effect;
  Frame first;
  Frame later;

  StepBy(effect, 32u);
  effect.Draw(first);
  StepBy(effect, 64u);
  effect.Draw(later);

  EXPECT_GT(CountLit(first), 32u);
  EXPECT_GT(CountLit(later), 32u);
  EXPECT_NE(CountDiffering(first, later), 0u);
}

/*!
 * Test that 5 steps in it draws the same on a frame with every voxel lit as on
 * a dark one.
 */
TEST_F(RadarTest, DarkensWhatTheFrameHeld) {
  Radar effect;
  StepBy(effect, 5u);
  Frame dark;
  Frame lit;
  lit.SetVoxels();

  effect.Draw(dark);
  effect.Draw(lit);

  EXPECT_NE(CountLit(dark), 0u);
  EXPECT_EQ(CountDiffering(dark, lit), 0u);
}

/*!
 * Test that it, which runs on and on, is never done: its end is the Playlist's
 * seconds.
 */
TEST_F(RadarTest, IsNeverDone) {
  static_assert(!Radar::IsDone(), "it runs on");
  EXPECT_FALSE(Radar::IsDone());
}

/*!
 * Test that a step takes 40 ms where it is made with no time of its own.
 */
TEST_F(RadarTest, StepsEach40Milliseconds) {
  Radar const effect;

  EXPECT_EQ(effect.GetMillisecondsPerStep(), 40u);
}

/*!
 * Test that a step takes the time it is made with.
 */
TEST_F(RadarTest, StepsEachTimeItIsMadeWith) {
  Radar const effect{25u};

  EXPECT_EQ(effect.GetMillisecondsPerStep(), 25u);
}

}  // namespace
}  // namespace ledcube
