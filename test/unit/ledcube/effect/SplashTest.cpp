// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/effect/Splash.h"

#include <gtest/gtest.h>
#include <stdint.h>

#include "ledcube/Frame.h"
#include "ledcube/animation/Animation.h"

namespace ledcube {
namespace {

static_assert(internal::IsAnimation<Splash>::kValue,
              "Splash is an animation a Player can play");

void StepBy(Splash& splash, uint8_t steps) {
  for (uint8_t i{0u}; i < steps; i++) {
    splash.Step();
  }
}

// The drop is the 2 x 2 voxels about the central axis.
TEST(SplashTest, StartsAsADropAtTheTop) {
  Splash const splash;
  Frame frame;

  splash.Draw(frame);

  EXPECT_EQ(frame.GetVoxelsXFast(3, 7), 0x18u);
  EXPECT_EQ(frame.GetVoxelsXFast(4, 7), 0x18u);
  EXPECT_EQ(frame.GetVoxelsXFast(3, 6), 0x00u);
}

TEST(SplashTest, DarkensWhatItFindsFirst) {
  Splash const splash;
  Frame frame;
  frame.SetVoxels();

  splash.Draw(frame);

  EXPECT_EQ(frame.GetVoxelsXFast(0, 0), 0x00u);
}

TEST(SplashTest, FallsALayerAStep) {
  Splash splash;
  StepBy(splash, 3u);
  Frame frame;

  splash.Draw(frame);

  EXPECT_EQ(frame.GetVoxelsXFast(3, 4), 0x18u);
  EXPECT_EQ(frame.GetVoxelsXFast(3, 5), 0x00u);
}

TEST(SplashTest, ReachesTheBottomAfter7Steps) {
  Splash splash;
  StepBy(splash, 7u);
  Frame frame;

  splash.Draw(frame);

  EXPECT_EQ(frame.GetVoxelsXFast(3, 0), 0x18u);
}

// Then a ring of radius 5 half voxels in the bottom layer, the drop gone.
TEST(SplashTest, SplashesARingAtTheBottom) {
  Splash splash;
  StepBy(splash, 8u);
  Frame frame;

  splash.Draw(frame);

  EXPECT_EQ(frame.GetVoxelsXFast(2, 0), 0x3Cu);
  EXPECT_EQ(frame.GetVoxelsXFast(3, 0), 0x24u);
}

// Two steps on, radius 9: out at the edges of the layer.
TEST(SplashTest, SpreadsTheRingOut) {
  Splash splash;
  StepBy(splash, 10u);
  Frame frame;

  splash.Draw(frame);

  EXPECT_EQ(frame.GetVoxelsXFast(0, 0), 0x7Eu);
  EXPECT_EQ(frame.GetVoxelsXFast(1, 0), 0xC3u);
}

TEST(SplashTest, IsNotDoneWhileTheRingSpreads) {
  Splash splash;

  StepBy(splash, 10u);

  EXPECT_FALSE(splash.IsDone());
}

TEST(SplashTest, IsDoneAndDarkOnceTheRingIsGone) {
  Splash splash;
  StepBy(splash, 11u);
  Frame frame;
  frame.SetVoxels();

  splash.Draw(frame);

  EXPECT_TRUE(splash.IsDone());
  EXPECT_EQ(frame.GetVoxelsXFast(0, 0), 0x00u);
  EXPECT_EQ(frame.GetVoxelsXFast(3, 0), 0x00u);
}

TEST(SplashTest, StaysAtItsEnd) {
  Splash splash;
  StepBy(splash, 20u);

  EXPECT_TRUE(splash.IsDone());
}

TEST(SplashTest, StepsEach60Milliseconds) {
  static_assert(Splash::GetMillisecondsPerStep() == 60u, "60 ms");
  EXPECT_EQ(Splash::GetMillisecondsPerStep(), 60u);
}

}  // namespace
}  // namespace ledcube
