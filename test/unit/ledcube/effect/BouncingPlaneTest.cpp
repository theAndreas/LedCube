// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/effect/BouncingPlane.h"

#include <gtest/gtest.h>
#include <stdint.h>

#include "ledcube/Frame.h"
#include "ledcube/animation/Animation.h"
#include "test/support/fixtures/unit/ledcube/effect/BouncingPlaneFixture.h"

namespace ledcube {
namespace {

// Tests, where the compiler checks it, that it has the members a Player calls,
// of the types Animation.h names.
TEST(BouncingPlaneTest, MeetsTheContractOfAnAnimation) {
  static_assert(internal::IsAnimation<BouncingPlane>::kValue,
                "BouncingPlane is an animation a Player can play");
}

// Tests the plane before a step: the layer at z 0, as it bounces along z first.
TEST(BouncingPlaneTest, StartsAsTheBottomLayer) {
  BouncingPlane const plane;
  Frame frame;

  plane.Draw(frame);

  EXPECT_EQ(frame.GetVoxelsZFast(2, 5), 0x01u);
  EXPECT_EQ(frame.GetVoxelsZFast(7, 0), 0x01u);
}

// Tests a frame lit in full, of which only the plane may stay lit.
TEST(BouncingPlaneTest, DarkensWhatItFindsFirst) {
  BouncingPlane const plane;
  Frame frame;
  frame.SetVoxels();

  plane.Draw(frame);

  EXPECT_EQ(frame.GetVoxelsZFast(2, 5), 0x01u);
}

// Tests 3 steps, which raise it to layer 3.
TEST(BouncingPlaneTest, RisesALayerAStep) {
  BouncingPlane plane;
  StepBy(plane, 3u);
  Frame frame;

  plane.Draw(frame);

  EXPECT_EQ(frame.GetVoxelsZFast(2, 5), 0x08u);
}

// Tests step 9, two after it reached the top at step 7: layer 5.
TEST(BouncingPlaneTest, FallsBackFromTheTop) {
  BouncingPlane plane;
  StepBy(plane, 9u);
  Frame frame;

  plane.Draw(frame);

  EXPECT_EQ(frame.GetVoxelsZFast(2, 5), 0x20u);
}

// Tests step 14, which brings it back to layer 0 and ends its bounce along z.
TEST(BouncingPlaneTest, ComesBackToTheBottomLayer) {
  BouncingPlane plane;
  StepBy(plane, 14u);
  Frame frame;

  plane.Draw(frame);

  EXPECT_EQ(frame.GetVoxelsZFast(2, 5), 0x01u);
}

// Tests step 15, the one after the bounce along z: the plane at x 0.
TEST(BouncingPlaneTest, TurnsToThePlaneAtXZeroAfterTheBottomLayer) {
  BouncingPlane plane;
  StepBy(plane, 15u);
  Frame frame;

  plane.Draw(frame);

  EXPECT_EQ(frame.GetVoxelsXFast(2, 5), 0x01u);
}

// Tests step 16, which moves the plane on to x 1.
TEST(BouncingPlaneTest, BouncesAlongX) {
  BouncingPlane plane;
  StepBy(plane, 16u);
  Frame frame;

  plane.Draw(frame);

  EXPECT_EQ(frame.GetVoxelsXFast(2, 5), 0x02u);
}

// Tests step 29, 14 steps after it turned to x, which brings it back to x 0.
TEST(BouncingPlaneTest, ComesBackToXZeroBeforeY) {
  BouncingPlane plane;
  StepBy(plane, 29u);
  Frame frame;

  plane.Draw(frame);

  EXPECT_EQ(frame.GetVoxelsXFast(2, 5), 0x01u);
}

// Tests step 31, two after the bounce along x ended: the plane at y 1.
TEST(BouncingPlaneTest, BouncesAlongYAfterX) {
  BouncingPlane plane;
  StepBy(plane, 31u);
  Frame frame;

  plane.Draw(frame);

  EXPECT_EQ(frame.GetVoxelsYFast(2, 5), 0x02u);
}

// Tests step 43, the last before the plane is back at y 0.
TEST(BouncingPlaneTest, IsNotDoneBeforeItBouncedAlongEachAxis) {
  BouncingPlane plane;

  StepBy(plane, 43u);

  EXPECT_FALSE(plane.IsDone());
}

// Tests step 44, which brings it back to y 0, along the last of the three axes.
TEST(BouncingPlaneTest, IsDoneOnceItBouncedAlongEachAxis) {
  BouncingPlane plane;

  StepBy(plane, 44u);

  EXPECT_TRUE(plane.IsDone());
}

// Tests steps past its end, which leave the plane at y 0.
TEST(BouncingPlaneTest, StaysAtItsEnd) {
  BouncingPlane plane;
  StepBy(plane, 50u);
  Frame frame;

  plane.Draw(frame);

  EXPECT_EQ(frame.GetVoxelsYFast(2, 5), 0x01u);
}

// Tests the time of a step, also where the compiler computes it.
TEST(BouncingPlaneTest, StepsEach60Milliseconds) {
  static_assert(BouncingPlane::GetMillisecondsPerStep() == 60u, "60 ms");

  EXPECT_EQ(BouncingPlane::GetMillisecondsPerStep(), 60u);
}

}  // namespace
}  // namespace ledcube
