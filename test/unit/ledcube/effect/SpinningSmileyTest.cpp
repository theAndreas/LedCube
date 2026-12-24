// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/effect/SpinningSmiley.h"

#include <gtest/gtest.h>

#include "ledcube/Frame.h"
#include "ledcube/animation/Animation.h"
#include "test/support/frames.h"
#include "test/support/stepping.h"

namespace ledcube {
namespace {

/*!
 * Test that SpinningSmiley has the members a Player calls, of the types
 * Animation.h names, as the compiler checks.
 */
TEST(SpinningSmileyTest, MeetsTheContractOfAnAnimation) {
  static_assert(internal::IsAnimation<SpinningSmiley>::kValue,
                "SpinningSmiley is an animation a Player can play");
}

/*!
 * Test that at the start its columns stand along x at y 4: the eyes and the
 * mouth within the ring, 26 voxels.
 */
TEST(SpinningSmileyTest, StartsAsASmileyAcrossTheCube) {
  SpinningSmiley const effect;
  Frame frame;

  effect.Draw(frame);

  EXPECT_EQ(frame.GetVoxelsX(4u, 7u), 0x3Cu);
  EXPECT_EQ(frame.GetVoxelsX(4u, 5u), 0xA5u);
  EXPECT_EQ(frame.GetVoxelsX(4u, 3u), 0xA5u);
  EXPECT_EQ(frame.GetVoxelsX(4u, 2u), 0x99u);
  EXPECT_EQ(frame.GetVoxelsX(4u, 0u), 0x3Cu);
  EXPECT_EQ(CountLit(frame), 26u);
}

/*!
 * Test that 16 steps turn it a quarter, onto the plane at x 4.
 */
TEST(SpinningSmileyTest, TurnsAQuarterIn16Steps) {
  SpinningSmiley effect;
  StepBy(effect, 16u);
  Frame frame;

  effect.Draw(frame);

  EXPECT_EQ(LitPlanesAlongX(frame), 0x10u);
  EXPECT_EQ(frame.GetVoxelsY(4u, 5u), 0xA5u);
  EXPECT_EQ(CountLit(frame), 26u);
}

/*!
 * Test that aslant, at an eighth of a turn, where columns 0 and 1 fall onto the
 * column at 1, 1, it shows the voxels of both.
 */
TEST(SpinningSmileyTest, KeepsBothColumnsWhereTwoFallOntoOne) {
  SpinningSmiley effect;
  StepBy(effect, 8u);
  Frame frame;

  effect.Draw(frame);

  EXPECT_EQ(frame.GetVoxelsZ(1u, 1u), 0x3Cu);
  EXPECT_EQ(frame.GetVoxelsZ(2u, 2u), 0xEBu);
}

/*!
 * Test that it, which runs on and on, is never done: its end is the Playlist's
 * seconds.
 */
TEST(SpinningSmileyTest, IsNeverDone) {
  static_assert(!SpinningSmiley::IsDone(), "it runs on");
  EXPECT_FALSE(SpinningSmiley::IsDone());
}

/*!
 * Test that 5 steps in it draws the same on a frame with every voxel lit as on
 * a dark one.
 */
TEST(SpinningSmileyTest, DarkensTheFrameFirst) {
  SpinningSmiley effect;
  StepBy(effect, 5u);
  Frame dark;
  Frame lit;
  lit.SetVoxels();

  effect.Draw(dark);
  effect.Draw(lit);

  EXPECT_EQ(CountDiffering(dark, lit), 0u);
}

/*!
 * Test that a step takes 40 ms where it is made with no time of its own.
 */
TEST(SpinningSmileyTest, StepsEach40Milliseconds) {
  SpinningSmiley const effect;

  EXPECT_EQ(effect.GetMillisecondsPerStep(), 40u);
}

/*!
 * Test that a step takes the time it is made with.
 */
TEST(SpinningSmileyTest, StepsEachTimeItIsMadeWith) {
  SpinningSmiley const effect{25u};

  EXPECT_EQ(effect.GetMillisecondsPerStep(), 25u);
}

}  // namespace
}  // namespace ledcube
