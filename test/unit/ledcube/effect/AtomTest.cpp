// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/effect/Atom.h"

#include <gtest/gtest.h>

#include "ledcube/Frame.h"
#include "ledcube/animation/Animation.h"
#include "test/support/frames.h"
#include "test/support/stepping.h"

namespace ledcube {
namespace {

/*!
 * Test that Atom has the members a Player calls, of the types
 * Animation.h names, as the compiler checks.
 */
TEST(AtomTest, MeetsTheContractOfAnAnimation) {
  static_assert(internal::IsAnimation<Atom>::kValue,
                "Atom is an animation a Player can play");
}

/*!
 * Test that a quarter turn on the 2 x 2 x 2 voxels about the center are lit,
 * and that no more than two voxels an electron are beside them.
 */
TEST(AtomTest, KeepsItsNucleusInTheCenter) {
  Atom effect;
  StepBy(effect, 16u);
  Frame frame;

  effect.Draw(frame);

  EXPECT_EQ(frame.GetVoxelsX(3u, 3u) >= 0x18u, true);
  EXPECT_EQ(frame.GetVoxel(4u, 4u, 4u), 1u);
  EXPECT_LE(CountLit(frame), 14u);
}

/*!
 * Test that at the start the electron across x, in the plane at x 3, is at y 7
 * and z 4, and a quarter turn later at y 4 and z 7; and that those across y and
 * z are a third and two thirds of a turn on, in the planes at y 3 and z 3.
 */
TEST(AtomTest, RunsAnElectronAcrossEachAxis) {
  Atom effect;
  Frame start;
  Frame quarter;

  effect.Draw(start);
  StepBy(effect, 16u);
  effect.Draw(quarter);

  EXPECT_EQ(start.GetVoxel(3u, 7u, 4u), 1u);
  EXPECT_EQ(start.GetVoxel(7u, 3u, 2u), 1u);
  EXPECT_EQ(start.GetVoxel(2u, 0u, 3u), 1u);
  EXPECT_EQ(quarter.GetVoxel(3u, 4u, 7u), 1u);
  EXPECT_EQ(quarter.GetVoxel(3u, 7u, 4u), 0u);
}

/*!
 * Test that an electron trails a voxel a sixteenth of a turn behind it: 4 steps
 * in, the place it started from is still lit, and a step later no more.
 */
TEST(AtomTest, TrailsATailBehindAnElectron) {
  Atom effect;
  Frame trailed;
  Frame later;

  StepBy(effect, 4u);
  effect.Draw(trailed);
  StepBy(effect, 8u);
  effect.Draw(later);

  EXPECT_EQ(trailed.GetVoxel(3u, 7u, 4u), 1u);
  EXPECT_EQ(trailed.GetVoxel(3u, 7u, 5u), 1u);
  EXPECT_EQ(later.GetVoxel(3u, 7u, 4u), 0u);
}

/*!
 * Test that it, which runs on and on, is never done: its end is the Playlist's
 * seconds.
 */
TEST(AtomTest, IsNeverDone) {
  static_assert(!Atom::IsDone(), "it runs on");
  EXPECT_FALSE(Atom::IsDone());
}

/*!
 * Test that 5 steps in it draws the same on a frame with every voxel lit as on
 * a dark one.
 */
TEST(AtomTest, DarkensTheFrameFirst) {
  Atom effect;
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
TEST(AtomTest, StepsEach30Milliseconds) {
  Atom const effect;

  EXPECT_EQ(effect.GetMillisecondsPerStep(), 30u);
}

/*!
 * Test that a step takes the time it is made with.
 */
TEST(AtomTest, StepsEachTimeItIsMadeWith) {
  Atom const effect{25u};

  EXPECT_EQ(effect.GetMillisecondsPerStep(), 25u);
}

}  // namespace
}  // namespace ledcube
