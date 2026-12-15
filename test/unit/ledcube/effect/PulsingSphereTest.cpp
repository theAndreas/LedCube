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

// Tests, where the compiler checks it, that it has the members a Player calls,
// of the types Animation.h names.
TEST(PulsingSphereTest, MeetsTheContractOfAnAnimation) {
  static_assert(internal::IsAnimation<PulsingSphere>::kValue,
                "PulsingSphere is an animation a Player can play");
}

// Tests the sphere before a step, of radius 3 half voxels: the eight voxels
// about the center.
TEST(PulsingSphereTest, StartsAsTheEightVoxelsAboutTheCenter) {
  PulsingSphere const sphere;
  Frame frame;

  sphere.Draw(frame);

  EXPECT_EQ(frame.GetVoxelsXFast(3, 3), 0x18u);
  EXPECT_EQ(frame.GetVoxelsXFast(2, 3), 0x00u);
}

// Tests a frame lit in full, of which only the shell may stay lit.
TEST(PulsingSphereTest, DarkensWhatItFindsFirst) {
  PulsingSphere const sphere;
  Frame frame;
  frame.SetVoxels();

  sphere.Draw(frame);

  EXPECT_EQ(frame.GetVoxelsXFast(0, 0), 0x00u);
}

// Tests the first step, radius 4: the shell about the eight voxels, which it
// leaves dark, as a radius of 2 would show the same as the one of 3.
TEST(PulsingSphereTest, GrowsBeyondTheCenterAtItsFirstStep) {
  PulsingSphere sphere;
  StepBy(sphere, 1u);
  Frame frame;

  sphere.Draw(frame);

  EXPECT_EQ(frame.GetVoxelsXFast(3, 3), 0x24u);
}

// Tests step 5, radius 8, four voxels: the shell touches the middle of each
// face, and is hollow inside.
TEST(PulsingSphereTest, GrowsToTouchTheFacesOfTheCube) {
  PulsingSphere sphere;
  StepBy(sphere, 5u);
  Frame frame;

  sphere.Draw(frame);

  EXPECT_EQ(frame.GetVoxelsXFast(3, 0), 0x3Cu);
  EXPECT_EQ(frame.GetVoxelsXFast(3, 3), 0x81u);
}

// Tests step 10, which brings it back to radius 3, against step 9.
TEST(PulsingSphereTest, IsDoneOnceBackAtTheCenter) {
  PulsingSphere sphere;
  StepBy(sphere, 9u);
  ASSERT_FALSE(sphere.IsDone());

  sphere.Step();

  EXPECT_TRUE(sphere.IsDone());
}

// Tests the time of a step, also where the compiler computes it.
TEST(PulsingSphereTest, StepsEach80Milliseconds) {
  static_assert(PulsingSphere::GetMillisecondsPerStep() == 80u, "80 ms");

  EXPECT_EQ(PulsingSphere::GetMillisecondsPerStep(), 80u);
}

// Tests steps past its end, which leave the eight voxels about the center.
TEST(PulsingSphereTest, StaysAtItsEnd) {
  PulsingSphere sphere;
  StepBy(sphere, 12u);
  Frame frame;

  sphere.Draw(frame);

  EXPECT_TRUE(sphere.IsDone());
  EXPECT_EQ(frame.GetVoxelsXFast(3, 3), 0x18u);
}

}  // namespace
}  // namespace ledcube
