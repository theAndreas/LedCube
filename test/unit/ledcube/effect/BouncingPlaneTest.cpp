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

/*!
 * Test that it has, where the compiler checks it, the members a Player calls,
 * of the types Animation.h names.
 */
TEST(BouncingPlaneTest, MeetsTheContractOfAnAnimation) {
  static_assert(internal::IsAnimation<BouncingPlane>::kValue,
                "BouncingPlane is an animation a Player can play");
}

/*!
 * Test that the plane before a step is the layer at z 0, as it bounces along z
 * first.
 */
TEST(BouncingPlaneTest, StartsAsTheBottomLayer) {
  BouncingPlane const plane;
  Frame frame;

  plane.Draw(frame);

  EXPECT_EQ(frame.GetVoxelsZ(2, 5), 0x01u);
  EXPECT_EQ(frame.GetVoxelsZ(7, 0), 0x01u);
}

/*!
 * Test that drawing on a frame lit in full darkens all of it but the
 * plane, in layer 0.
 */
TEST(BouncingPlaneTest, DarkensWhatItFindsFirst) {
  BouncingPlane const plane;
  Frame frame;
  frame.SetVoxels();

  plane.Draw(frame);

  EXPECT_EQ(frame.GetVoxelsZ(2, 5), 0x01u);
}

/*!
 * Test that 3 steps raise the plane to layer 3.
 */
TEST(BouncingPlaneTest, RisesALayerAStep) {
  BouncingPlane plane;
  StepBy(plane, 3u);
  Frame frame;

  plane.Draw(frame);

  EXPECT_EQ(frame.GetVoxelsZ(2, 5), 0x08u);
}

/*!
 * Test that at step 9, two after it reached the top at step 7, the plane is in
 * layer 5.
 */
TEST(BouncingPlaneTest, FallsBackFromTheTop) {
  BouncingPlane plane;
  StepBy(plane, 9u);
  Frame frame;

  plane.Draw(frame);

  EXPECT_EQ(frame.GetVoxelsZ(2, 5), 0x20u);
}

/*!
 * Test that step 14 brings the plane back to layer 0 and ends its bounce along
 * z.
 */
TEST(BouncingPlaneTest, ComesBackToTheBottomLayer) {
  BouncingPlane plane;
  StepBy(plane, 14u);
  Frame frame;

  plane.Draw(frame);

  EXPECT_EQ(frame.GetVoxelsZ(2, 5), 0x01u);
}

/*!
 * Test that at step 15, the one after the bounce along z, the plane is the one
 * at x 0.
 */
TEST(BouncingPlaneTest, TurnsToThePlaneAtXZeroAfterTheBottomLayer) {
  BouncingPlane plane;
  StepBy(plane, 15u);
  Frame frame;

  plane.Draw(frame);

  EXPECT_EQ(frame.GetVoxelsX(2, 5), 0x01u);
}

/*!
 * Test that step 16 moves the plane on to x 1.
 */
TEST(BouncingPlaneTest, BouncesAlongX) {
  BouncingPlane plane;
  StepBy(plane, 16u);
  Frame frame;

  plane.Draw(frame);

  EXPECT_EQ(frame.GetVoxelsX(2, 5), 0x02u);
}

/*!
 * Test that step 29, 14 steps after it turned to x, brings the plane back to
 * x 0.
 */
TEST(BouncingPlaneTest, ComesBackToXZeroBeforeY) {
  BouncingPlane plane;
  StepBy(plane, 29u);
  Frame frame;

  plane.Draw(frame);

  EXPECT_EQ(frame.GetVoxelsX(2, 5), 0x01u);
}

/*!
 * Test that at step 31, two after the bounce along x ended, the plane is at
 * y 1.
 */
TEST(BouncingPlaneTest, BouncesAlongYAfterX) {
  BouncingPlane plane;
  StepBy(plane, 31u);
  Frame frame;

  plane.Draw(frame);

  EXPECT_EQ(frame.GetVoxelsY(2, 5), 0x02u);
}

/*!
 * Test that at step 43, the last before the plane is back at y 0, it is not
 * done.
 */
TEST(BouncingPlaneTest, IsNotDoneBeforeItBouncedAlongEachAxis) {
  BouncingPlane plane;

  StepBy(plane, 43u);

  EXPECT_FALSE(plane.IsDone());
}

/*!
 * Test that the plane is done at step 44, which brings it back to y 0, along
 * the last of the three axes.
 */
TEST(BouncingPlaneTest, IsDoneOnceItBouncedAlongEachAxis) {
  BouncingPlane plane;

  StepBy(plane, 44u);

  EXPECT_TRUE(plane.IsDone());
}

/*!
 * Test that steps past its end leave the plane at y 0.
 */
TEST(BouncingPlaneTest, StaysAtItsEnd) {
  BouncingPlane plane;
  StepBy(plane, 50u);
  Frame frame;

  plane.Draw(frame);

  EXPECT_EQ(frame.GetVoxelsY(2, 5), 0x01u);
}

/*!
 * Test that a step takes 60 ms where it is made with no time of its own.
 */
TEST(BouncingPlaneTest, StepsEach60Milliseconds) {
  BouncingPlane const effect{};

  EXPECT_EQ(effect.GetMillisecondsPerStep(), 60u);
}

/*!
 * Test that a step takes the time it is made with.
 */
TEST(BouncingPlaneTest, StepsEachTimeItIsMadeWith) {
  BouncingPlane const effect{25u};

  EXPECT_EQ(effect.GetMillisecondsPerStep(), 25u);
}

}  // namespace
}  // namespace ledcube
