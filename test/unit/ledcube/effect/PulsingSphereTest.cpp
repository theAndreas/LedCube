// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/effect/PulsingSphere.h"

#include <gtest/gtest.h>
#include <stdint.h>

#include "ledcube/Frame.h"
#include "ledcube/animation/Animation.h"
#include "test/support/fixtures/unit/ledcube/effect/PulsingSphereFixture.h"

namespace ledcube {
namespace {

/*!
 * Test that PulsingSphere has the members a Player calls, of the types
 * Animation.h names, as the compiler checks.
 */
TEST(PulsingSphereTest, MeetsTheContractOfAnAnimation) {
  static_assert(internal::IsAnimation<PulsingSphere>::kValue,
                "PulsingSphere is an animation a Player can play");
}

/*!
 * Test that before a step the sphere, of radius 3 half voxels, is the eight
 * voxels about the center.
 */
TEST(PulsingSphereTest, StartsAsTheEightVoxelsAboutTheCenter) {
  PulsingSphere const sphere;
  Frame frame;

  sphere.Draw(frame);

  EXPECT_EQ(frame.GetVoxelsX(3, 3), 0x18u);
  EXPECT_EQ(frame.GetVoxelsX(2, 3), 0x00u);
}

/*!
 * Test that drawing on a frame lit in full darkens all of it but the shell.
 */
TEST(PulsingSphereTest, DarkensWhatItFindsFirst) {
  PulsingSphere const sphere;
  Frame frame;
  frame.SetVoxels();

  sphere.Draw(frame);

  EXPECT_EQ(frame.GetVoxelsX(0, 0), 0x00u);
}

/*!
 * Test that the first step goes to radius 4, the shell about the eight
 * voxels, which it leaves dark, as a radius of 2 would show the same as the
 * one of 3.
 */
TEST(PulsingSphereTest, GrowsBeyondTheCenterAtItsFirstStep) {
  PulsingSphere sphere;
  StepBy(sphere, 1u);
  Frame frame;

  sphere.Draw(frame);

  EXPECT_EQ(frame.GetVoxelsX(3, 3), 0x24u);
}

/*!
 * Test that at step 5, radius 8, four voxels, the shell touches the middle
 * of each face, and is hollow inside.
 */
TEST(PulsingSphereTest, GrowsToTouchTheFacesOfTheCube) {
  PulsingSphere sphere;
  StepBy(sphere, 5u);
  Frame frame;

  sphere.Draw(frame);

  EXPECT_EQ(frame.GetVoxelsX(3, 0), 0x3Cu);
  EXPECT_EQ(frame.GetVoxelsX(3, 3), 0x81u);
}

/*!
 * Test that it is done at step 10, which brings it back to radius 3, and not
 * at step 9.
 *
 * - After step 9, it is not done.
 * - After step 10, it is.
 */
TEST(PulsingSphereTest, IsDoneOnceBackAtTheCenter) {
  PulsingSphere sphere;
  StepBy(sphere, 9u);
  ASSERT_FALSE(sphere.IsDone());

  sphere.Step();

  EXPECT_TRUE(sphere.IsDone());
}

/*!
 * Test that a step takes 80 ms where it is made with no time of its own.
 */
TEST(PulsingSphereTest, StepsEach80Milliseconds) {
  PulsingSphere const effect{};

  EXPECT_EQ(effect.GetMillisecondsPerStep(), 80u);
}

/*!
 * Test that a step takes the time it is made with.
 */
TEST(PulsingSphereTest, StepsEachTimeItIsMadeWith) {
  PulsingSphere const effect{25u};

  EXPECT_EQ(effect.GetMillisecondsPerStep(), 25u);
}

/*!
 * Test that steps past its end leave the eight voxels about the center.
 */
TEST(PulsingSphereTest, StaysAtItsEnd) {
  PulsingSphere sphere;
  StepBy(sphere, 12u);
  Frame frame;

  sphere.Draw(frame);

  EXPECT_TRUE(sphere.IsDone());
  EXPECT_EQ(frame.GetVoxelsX(3, 3), 0x18u);
}

}  // namespace
}  // namespace ledcube
