// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/effect/TippingPlane.h"

#include <gtest/gtest.h>

#include "ledcube/Frame.h"
#include "ledcube/animation/Animation.h"
#include "test/support/frames.h"
#include "test/support/stepping.h"

namespace ledcube {
namespace {

/*!
 * Test that TippingPlane has the members a Player calls, of the types
 * Animation.h names, as the compiler checks.
 */
TEST(TippingPlaneTest, MeetsTheContractOfAnAnimation) {
  static_assert(internal::IsAnimation<TippingPlane>::kValue,
                "TippingPlane is an animation a Player can play");
}

/*!
 * Test that it starts as layer 4 and is, a quarter turn of 16 steps later, the
 * upright plane at y 4.
 */
TEST(TippingPlaneTest, StartsLevelAndStandsUprightAfterAQuarter) {
  TippingPlane effect;
  Frame level;
  Frame upright;

  effect.Draw(level);
  StepBy(effect, 16u);
  effect.Draw(upright);

  EXPECT_EQ(LitLayers(level), 0x10u);
  EXPECT_EQ(CountLit(level), 64u);
  EXPECT_EQ(LitLayers(upright), 0xFFu);
  EXPECT_EQ(upright.GetVoxelsX(4u, 0u), 0xFFu);
  EXPECT_EQ(CountLit(upright), 64u);
}

/*!
 * Test that it, which runs on and on, is never done: its end is the Playlist's
 * seconds.
 */
TEST(TippingPlaneTest, IsNeverDone) {
  static_assert(!TippingPlane::IsDone(), "it runs on");
  EXPECT_FALSE(TippingPlane::IsDone());
}

/*!
 * Test that 5 steps in it draws the same on a frame with every voxel lit as on
 * a dark one.
 */
TEST(TippingPlaneTest, DarkensTheFrameFirst) {
  TippingPlane effect;
  StepBy(effect, 5u);
  Frame dark;
  Frame lit;
  lit.SetVoxels();

  effect.Draw(dark);
  effect.Draw(lit);

  EXPECT_EQ(CountDiffering(dark, lit), 0u);
}

/*!
 * Test that a step takes 30 ms where it is made with no time of its own.
 */
TEST(TippingPlaneTest, StepsEach30Milliseconds) {
  TippingPlane const effect;

  EXPECT_EQ(effect.GetMillisecondsPerStep(), 30u);
}

/*!
 * Test that a step takes the time it is made with.
 */
TEST(TippingPlaneTest, StepsEachTimeItIsMadeWith) {
  TippingPlane const effect{25u};

  EXPECT_EQ(effect.GetMillisecondsPerStep(), 25u);
}

}  // namespace
}  // namespace ledcube
