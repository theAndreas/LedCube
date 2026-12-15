// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/effect/Splash.h"

#include <gtest/gtest.h>
#include <stdint.h>

#include "ledcube/Frame.h"
#include "ledcube/animation/Animation.h"
#include "test/support/fixtures/unit/ledcube/effect/SplashFixture.h"

namespace ledcube {
namespace {

// Tests, where the compiler checks it, that it has the members a Player calls,
// of the types Animation.h names.
TEST(SplashTest, MeetsTheContractOfAnAnimation) {
  static_assert(internal::IsAnimation<Splash>::kValue,
                "Splash is an animation a Player can play");
}

// Tests the drop before a step: the 2 x 2 voxels about the central axis, in the
// top layer.
TEST(SplashTest, StartsAsADropAtTheTop) {
  Splash const splash;
  Frame frame;

  splash.Draw(frame);

  EXPECT_EQ(frame.GetVoxelsXFast(3, 7), 0x18u);
  EXPECT_EQ(frame.GetVoxelsXFast(4, 7), 0x18u);
  EXPECT_EQ(frame.GetVoxelsXFast(3, 6), 0x00u);
}

// Tests a frame lit in full, of which only the drop may stay lit.
TEST(SplashTest, DarkensWhatItFindsFirst) {
  Splash const splash;
  Frame frame;
  frame.SetVoxels();

  splash.Draw(frame);

  EXPECT_EQ(frame.GetVoxelsXFast(0, 0), 0x00u);
}

// Tests 3 steps, which bring the drop down to layer 4.
TEST(SplashTest, FallsALayerAStep) {
  Splash splash;
  StepBy(splash, 3u);
  Frame frame;

  splash.Draw(frame);

  EXPECT_EQ(frame.GetVoxelsXFast(3, 4), 0x18u);
  EXPECT_EQ(frame.GetVoxelsXFast(3, 5), 0x00u);
}

// Tests step 7, the last of the fall: the drop in the bottom layer.
TEST(SplashTest, ReachesTheBottomAfter7Steps) {
  Splash splash;
  StepBy(splash, 7u);
  Frame frame;

  splash.Draw(frame);

  EXPECT_EQ(frame.GetVoxelsXFast(3, 0), 0x18u);
}

// Tests step 8, the first after the fall: a ring of radius 5 half voxels in the
// bottom layer, the drop gone.
TEST(SplashTest, SplashesARingAtTheBottom) {
  Splash splash;
  StepBy(splash, 8u);
  Frame frame;

  splash.Draw(frame);

  EXPECT_EQ(frame.GetVoxelsXFast(2, 0), 0x3Cu);
  EXPECT_EQ(frame.GetVoxelsXFast(3, 0), 0x24u);
}

// Tests step 10, two steps on: radius 9, out at the edges of the layer.
TEST(SplashTest, SpreadsTheRingOut) {
  Splash splash;
  StepBy(splash, 10u);
  Frame frame;

  splash.Draw(frame);

  EXPECT_EQ(frame.GetVoxelsXFast(0, 0), 0x7Eu);
  EXPECT_EQ(frame.GetVoxelsXFast(1, 0), 0xC3u);
}

// Tests step 10, the last ring.
TEST(SplashTest, IsNotDoneWhileTheRingSpreads) {
  Splash splash;

  StepBy(splash, 10u);

  EXPECT_FALSE(splash.IsDone());
}

// Tests step 11 on a frame lit in full: the ring gone, the cube dark.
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

// Tests steps past its end, at which it stays done.
TEST(SplashTest, StaysAtItsEnd) {
  Splash splash;
  StepBy(splash, 20u);

  EXPECT_TRUE(splash.IsDone());
}

// Tests the time of a step, also where the compiler computes it.
TEST(SplashTest, StepsEach60Milliseconds) {
  static_assert(Splash::GetMillisecondsPerStep() == 60u, "60 ms");
  EXPECT_EQ(Splash::GetMillisecondsPerStep(), 60u);
}

}  // namespace
}  // namespace ledcube
