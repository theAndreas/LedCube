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

// Tests, where the compiler checks it, that it has the members a Player calls,
// of the types Animation.h names.
TEST(SpinningPlaneTest, MeetsTheContractOfAnAnimation) {
  static_assert(internal::IsAnimation<SpinningPlane>::kValue,
                "SpinningPlane is an animation a Player can play");
}

// Tests angle 0, before a step: the plane is the row at y 4, from x 0 to x 7,
// in every layer.
TEST(SpinningPlaneTest, StartsAsTheRowsAtYFour) {
  SpinningPlane const plane;
  Frame frame;

  plane.Draw(frame);

  EXPECT_EQ(frame.GetVoxelsXFast(4, 0), 0xFFu);
  EXPECT_EQ(frame.GetVoxelsXFast(4, 7), 0xFFu);
  EXPECT_EQ(frame.GetVoxelsXFast(3, 0), 0x00u);
}

// Tests a frame lit in full, of which only the plane may stay lit.
TEST(SpinningPlaneTest, DarkensWhatItFindsFirst) {
  SpinningPlane const plane;
  Frame frame;
  frame.SetVoxels();

  plane.Draw(frame);

  EXPECT_EQ(frame.GetVoxelsXFast(0, 0), 0x00u);
}

// Tests 8 steps, an eighth of a turn: the diagonal from (1, 1) to (6, 6), not
// the other one.
TEST(SpinningPlaneTest, TurnsAnEighthIn8Steps) {
  SpinningPlane plane;
  StepBy(plane, 8u);
  Frame frame;

  plane.Draw(frame);

  EXPECT_EQ(frame.GetVoxelFast(1, 1, 3), 1u);
  EXPECT_EQ(frame.GetVoxelFast(6, 6, 3), 1u);
  EXPECT_EQ(frame.GetVoxelFast(6, 1, 3), 0u);
}

// Tests 16 steps, a quarter turn: the column at x 4, from y 0 to y 7.
TEST(SpinningPlaneTest, TurnsAQuarterIn16Steps) {
  SpinningPlane plane;
  StepBy(plane, 16u);
  Frame frame;

  plane.Draw(frame);

  EXPECT_EQ(frame.GetVoxelsYFast(4, 5), 0xFFu);
}

// Tests a spinning plane, which runs on and on: its end is the Playlist's
// seconds.
TEST(SpinningPlaneTest, IsNeverDone) {
  static_assert(!SpinningPlane::IsDone(), "a spinning plane runs on");
  EXPECT_FALSE(SpinningPlane::IsDone());
}

// Tests the time of a step, also where the compiler computes it.
TEST(SpinningPlaneTest, StepsEach30Milliseconds) {
  static_assert(SpinningPlane::GetMillisecondsPerStep() == 30u, "30 ms");
  EXPECT_EQ(SpinningPlane::GetMillisecondsPerStep(), 30u);
}

}  // namespace
}  // namespace ledcube
