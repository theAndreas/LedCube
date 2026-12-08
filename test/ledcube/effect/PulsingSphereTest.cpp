// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/effect/PulsingSphere.h"

#include <gtest/gtest.h>
#include <stdint.h>

#include "ledcube/Frame.h"
#include "ledcube/animation/Animation.h"

namespace ledcube {
namespace {

static_assert(internal::IsAnimation<PulsingSphere>::kValue,
              "PulsingSphere is an animation a Player can play");

void StepBy(PulsingSphere& sphere, uint8_t steps) {
  for (uint8_t i{0u}; i < steps; i++) {
    sphere.Step();
  }
}

TEST(PulsingSphereTest, StartsAsTheEightVoxelsAboutTheCenter) {
  PulsingSphere const sphere;
  Frame frame;

  sphere.Draw(frame);

  EXPECT_EQ(frame.GetVoxelsXFast(3, 3), 0x18u);
  EXPECT_EQ(frame.GetVoxelsXFast(2, 3), 0x00u);
}

TEST(PulsingSphereTest, DarkensWhatItFindsFirst) {
  PulsingSphere const sphere;
  Frame frame;
  frame.SetVoxels();

  sphere.Draw(frame);

  EXPECT_EQ(frame.GetVoxelsXFast(0, 0), 0x00u);
}

// A step on, radius 4: the shell about the eight voxels, which it leaves
// dark, as the radius of 2 would show the same as the one of 3.
TEST(PulsingSphereTest, GrowsBeyondTheCenterAtItsFirstStep) {
  PulsingSphere sphere;
  StepBy(sphere, 1u);
  Frame frame;

  sphere.Draw(frame);

  EXPECT_EQ(frame.GetVoxelsXFast(3, 3), 0x24u);
}

// At radius 8, four voxels, the shell touches the middle of each face, and
// is hollow inside.
TEST(PulsingSphereTest, GrowsToTouchTheFacesOfTheCube) {
  PulsingSphere sphere;
  StepBy(sphere, 5u);
  Frame frame;

  sphere.Draw(frame);

  EXPECT_EQ(frame.GetVoxelsXFast(3, 0), 0x3Cu);
  EXPECT_EQ(frame.GetVoxelsXFast(3, 3), 0x81u);
}

TEST(PulsingSphereTest, IsDoneOnceBackAtTheCenter) {
  PulsingSphere sphere;
  StepBy(sphere, 9u);
  ASSERT_FALSE(sphere.IsDone());

  sphere.Step();

  EXPECT_TRUE(sphere.IsDone());
}

TEST(PulsingSphereTest, StepsEach80Milliseconds) {
  static_assert(PulsingSphere::GetMillisecondsPerStep() == 80u, "80 ms");

  EXPECT_EQ(PulsingSphere::GetMillisecondsPerStep(), 80u);
}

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
