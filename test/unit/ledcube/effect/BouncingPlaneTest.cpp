// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/effect/BouncingPlane.h"

#include <gtest/gtest.h>
#include <stdint.h>

#include "ledcube/Frame.h"
#include "ledcube/animation/Animation.h"

namespace ledcube {
namespace {

static_assert(internal::IsAnimation<BouncingPlane>::kValue,
              "BouncingPlane is an animation a Player can play");

// Makes `steps` steps of `plane`.
void StepBy(BouncingPlane& plane, uint8_t steps) {
  for (uint8_t i{0u}; i < steps; i++) {
    plane.Step();
  }
}

TEST(BouncingPlaneTest, StartsAsTheBottomLayer) {
  BouncingPlane const plane;
  Frame frame;

  plane.Draw(frame);

  EXPECT_EQ(frame.GetVoxelsZFast(2, 5), 0x01u);
  EXPECT_EQ(frame.GetVoxelsZFast(7, 0), 0x01u);
}

TEST(BouncingPlaneTest, DarkensWhatItFindsFirst) {
  BouncingPlane const plane;
  Frame frame;
  frame.SetVoxels();

  plane.Draw(frame);

  EXPECT_EQ(frame.GetVoxelsZFast(2, 5), 0x01u);
}

TEST(BouncingPlaneTest, RisesALayerAStep) {
  BouncingPlane plane;
  StepBy(plane, 3u);
  Frame frame;

  plane.Draw(frame);

  EXPECT_EQ(frame.GetVoxelsZFast(2, 5), 0x08u);
}

TEST(BouncingPlaneTest, FallsBackFromTheTop) {
  BouncingPlane plane;
  StepBy(plane, 9u);
  Frame frame;

  plane.Draw(frame);

  EXPECT_EQ(frame.GetVoxelsZFast(2, 5), 0x20u);
}

TEST(BouncingPlaneTest, ComesBackToTheBottomLayer) {
  BouncingPlane plane;
  StepBy(plane, 14u);
  Frame frame;

  plane.Draw(frame);

  EXPECT_EQ(frame.GetVoxelsZFast(2, 5), 0x01u);
}

TEST(BouncingPlaneTest, TurnsToThePlaneAtXZeroAfterTheBottomLayer) {
  BouncingPlane plane;
  StepBy(plane, 15u);
  Frame frame;

  plane.Draw(frame);

  EXPECT_EQ(frame.GetVoxelsXFast(2, 5), 0x01u);
}

TEST(BouncingPlaneTest, BouncesAlongX) {
  BouncingPlane plane;
  StepBy(plane, 16u);
  Frame frame;

  plane.Draw(frame);

  EXPECT_EQ(frame.GetVoxelsXFast(2, 5), 0x02u);
}

TEST(BouncingPlaneTest, ComesBackToXZeroBeforeY) {
  BouncingPlane plane;
  StepBy(plane, 29u);
  Frame frame;

  plane.Draw(frame);

  EXPECT_EQ(frame.GetVoxelsXFast(2, 5), 0x01u);
}

TEST(BouncingPlaneTest, BouncesAlongYAfterX) {
  BouncingPlane plane;
  StepBy(plane, 31u);
  Frame frame;

  plane.Draw(frame);

  EXPECT_EQ(frame.GetVoxelsYFast(2, 5), 0x02u);
}

TEST(BouncingPlaneTest, IsNotDoneBeforeItBouncedAlongEachAxis) {
  BouncingPlane plane;

  StepBy(plane, 43u);

  EXPECT_FALSE(plane.IsDone());
}

TEST(BouncingPlaneTest, IsDoneOnceItBouncedAlongEachAxis) {
  BouncingPlane plane;

  StepBy(plane, 44u);

  EXPECT_TRUE(plane.IsDone());
}

TEST(BouncingPlaneTest, StaysAtItsEnd) {
  BouncingPlane plane;
  StepBy(plane, 50u);
  Frame frame;

  plane.Draw(frame);

  EXPECT_EQ(frame.GetVoxelsYFast(2, 5), 0x01u);
}

TEST(BouncingPlaneTest, StepsEach60Milliseconds) {
  static_assert(BouncingPlane::GetMillisecondsPerStep() == 60u, "60 ms");

  EXPECT_EQ(BouncingPlane::GetMillisecondsPerStep(), 60u);
}

}  // namespace
}  // namespace ledcube
