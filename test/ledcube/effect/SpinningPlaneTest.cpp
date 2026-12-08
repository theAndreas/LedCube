// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/effect/SpinningPlane.h"

#include <gtest/gtest.h>
#include <stdint.h>

#include "ledcube/Frame.h"
#include "ledcube/animation/Animation.h"

namespace ledcube {
namespace {

static_assert(internal::IsAnimation<SpinningPlane>::kValue,
              "SpinningPlane is an animation a Player can play");

void StepBy(SpinningPlane& plane, uint8_t steps) {
  for (uint8_t i{0u}; i < steps; i++) {
    plane.Step();
  }
}

// At angle 0 the plane is the row at y 4, from x 0 to x 7, in every layer.
TEST(SpinningPlaneTest, StartsAsTheRowsAtYFour) {
  SpinningPlane const plane;
  Frame frame;

  plane.Draw(frame);

  EXPECT_EQ(frame.GetVoxelsXFast(4, 0), 0xFFu);
  EXPECT_EQ(frame.GetVoxelsXFast(4, 7), 0xFFu);
  EXPECT_EQ(frame.GetVoxelsXFast(3, 0), 0x00u);
}

TEST(SpinningPlaneTest, DarkensWhatItFindsFirst) {
  SpinningPlane const plane;
  Frame frame;
  frame.SetVoxels();

  plane.Draw(frame);

  EXPECT_EQ(frame.GetVoxelsXFast(0, 0), 0x00u);
}

// 8 steps, an eighth of a turn: the diagonal from (1, 1) to (6, 6).
TEST(SpinningPlaneTest, TurnsAnEighthIn8Steps) {
  SpinningPlane plane;
  StepBy(plane, 8u);
  Frame frame;

  plane.Draw(frame);

  EXPECT_EQ(frame.GetVoxelFast(1, 1, 3), 1u);
  EXPECT_EQ(frame.GetVoxelFast(6, 6, 3), 1u);
  EXPECT_EQ(frame.GetVoxelFast(6, 1, 3), 0u);
}

// 16 steps, a quarter turn: the column at x 4, from y 0 to y 7.
TEST(SpinningPlaneTest, TurnsAQuarterIn16Steps) {
  SpinningPlane plane;
  StepBy(plane, 16u);
  Frame frame;

  plane.Draw(frame);

  EXPECT_EQ(frame.GetVoxelsYFast(4, 5), 0xFFu);
}

TEST(SpinningPlaneTest, IsNeverDone) {
  static_assert(!SpinningPlane::IsDone(), "a spinning plane runs on");
  EXPECT_FALSE(SpinningPlane::IsDone());
}

TEST(SpinningPlaneTest, StepsEach30Milliseconds) {
  static_assert(SpinningPlane::GetMillisecondsPerStep() == 30u, "30 ms");
  EXPECT_EQ(SpinningPlane::GetMillisecondsPerStep(), 30u);
}

}  // namespace
}  // namespace ledcube
