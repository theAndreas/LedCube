// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/effect/TwistedPlane.h"

#include <gtest/gtest.h>

#include "ledcube/Frame.h"
#include "ledcube/animation/Animation.h"
#include "test/support/frames.h"
#include "test/support/stepping.h"

namespace ledcube {
namespace {

/*!
 * Test that TwistedPlane has the members a Player calls, of the types
 * Animation.h names, as the compiler checks.
 */
TEST(TwistedPlaneTest, MeetsTheContractOfAnAnimation) {
  static_assert(internal::IsAnimation<TwistedPlane>::kValue,
                "TwistedPlane is an animation a Player can play");
}

/*!
 * Test that the bottom layer starts as the row along x at y 4, and the top
 * one, 56 of 256 further, runs from 3, 0 to 4, 7. The rows are 58 voxels
 * together, as one aslant spans its circle in fewer than 8.
 */
TEST(TwistedPlaneTest, TurnsEachLayerFurtherThanTheOneBelow) {
  TwistedPlane const effect;
  Frame frame;

  effect.Draw(frame);

  EXPECT_EQ(frame.GetVoxelsX(4u, 0u), 0xFFu);
  EXPECT_EQ(frame.GetVoxel(3u, 0u, 7u), 1u);
  EXPECT_EQ(frame.GetVoxel(4u, 7u, 7u), 1u);
  EXPECT_EQ(frame.GetVoxel(0u, 4u, 7u), 0u);
  EXPECT_EQ(CountLit(frame), 58u);
}

/*!
 * Test that 16 steps turn the bottom layer a quarter, to the row along y at x
 * 4.
 */
TEST(TwistedPlaneTest, TurnsAQuarterIn16Steps) {
  TwistedPlane effect;
  StepBy(effect, 16u);
  Frame frame;

  effect.Draw(frame);

  EXPECT_EQ(frame.GetVoxelsY(4u, 0u), 0xFFu);
}

/*!
 * Test that it, which runs on and on, is never done: its end is the Playlist's
 * seconds.
 */
TEST(TwistedPlaneTest, IsNeverDone) {
  static_assert(!TwistedPlane::IsDone(), "it runs on");
  EXPECT_FALSE(TwistedPlane::IsDone());
}

/*!
 * Test that 5 steps in it draws the same on a frame with every voxel lit as on
 * a dark one.
 */
TEST(TwistedPlaneTest, DarkensTheFrameFirst) {
  TwistedPlane effect;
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
TEST(TwistedPlaneTest, StepsEach30Milliseconds) {
  TwistedPlane const effect;

  EXPECT_EQ(effect.GetMillisecondsPerStep(), 30u);
}

/*!
 * Test that a step takes the time it is made with.
 */
TEST(TwistedPlaneTest, StepsEachTimeItIsMadeWith) {
  TwistedPlane const effect{25u};

  EXPECT_EQ(effect.GetMillisecondsPerStep(), 25u);
}

}  // namespace
}  // namespace ledcube
