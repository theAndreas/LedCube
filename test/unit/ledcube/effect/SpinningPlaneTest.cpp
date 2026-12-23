// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/effect/SpinningPlane.h"

#include <gtest/gtest.h>
#include <stdint.h>

#include "ledcube/Frame.h"
#include "ledcube/animation/Animation.h"
#include "test/support/fixtures/unit/ledcube/effect/SpinningPlaneFixture.h"

namespace ledcube {
namespace {

/*!
 * Test that SpinningPlane has the members a Player calls, of the types
 * Animation.h names, as the compiler checks.
 */
TEST(SpinningPlaneTest, MeetsTheContractOfAnAnimation) {
  static_assert(internal::IsAnimation<SpinningPlane>::kValue,
                "SpinningPlane is an animation a Player can play");
}

/*!
 * Test that at angle 0, before a step, the plane is the row at y 4, from x 0
 * to x 7, in every layer.
 */
TEST(SpinningPlaneTest, StartsAsTheRowsAtYFour) {
  SpinningPlane const plane;
  Frame frame;

  plane.Draw(frame);

  EXPECT_EQ(frame.GetVoxelsX(4, 0), 0xFFu);
  EXPECT_EQ(frame.GetVoxelsX(4, 7), 0xFFu);
  EXPECT_EQ(frame.GetVoxelsX(3, 0), 0x00u);
}

/*!
 * Test that drawing on a frame lit in full darkens all of it but the plane.
 */
TEST(SpinningPlaneTest, DarkensWhatItFindsFirst) {
  SpinningPlane const plane;
  Frame frame;
  frame.SetVoxels();

  plane.Draw(frame);

  EXPECT_EQ(frame.GetVoxelsX(0, 0), 0x00u);
}

/*!
 * Test that 8 steps, an eighth of a turn, give the diagonal from (1, 1) to
 * (6, 6), not the other one.
 */
TEST(SpinningPlaneTest, TurnsAnEighthIn8Steps) {
  SpinningPlane plane;
  StepBy(plane, 8u);
  Frame frame;

  plane.Draw(frame);

  EXPECT_EQ(frame.GetVoxel(1, 1, 3), 1u);
  EXPECT_EQ(frame.GetVoxel(6, 6, 3), 1u);
  EXPECT_EQ(frame.GetVoxel(6, 1, 3), 0u);
}

/*!
 * Test that 16 steps, a quarter turn, give the column at x 4, from y 0 to
 * y 7.
 */
TEST(SpinningPlaneTest, TurnsAQuarterIn16Steps) {
  SpinningPlane plane;
  StepBy(plane, 16u);
  Frame frame;

  plane.Draw(frame);

  EXPECT_EQ(frame.GetVoxelsY(4, 5), 0xFFu);
}

/*!
 * Test that a spinning plane, which runs on and on, is never done: its end
 * is the Playlist's seconds.
 */
TEST(SpinningPlaneTest, IsNeverDone) {
  static_assert(!SpinningPlane::IsDone(), "a spinning plane runs on");
  EXPECT_FALSE(SpinningPlane::IsDone());
}

/*!
 * Test that a step takes 30 ms where it is made with no time of its own.
 */
TEST(SpinningPlaneTest, StepsEach30Milliseconds) {
  SpinningPlane const effect{};

  EXPECT_EQ(effect.GetMillisecondsPerStep(), 30u);
}

/*!
 * Test that a step takes the time it is made with.
 */
TEST(SpinningPlaneTest, StepsEachTimeItIsMadeWith) {
  SpinningPlane const effect{25u};

  EXPECT_EQ(effect.GetMillisecondsPerStep(), 25u);
}

}  // namespace
}  // namespace ledcube
