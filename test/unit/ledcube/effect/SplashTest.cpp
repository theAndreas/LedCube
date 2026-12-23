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

/*!
 * Test that Splash has the members a Player calls, of the types
 * Animation.h names, as the compiler checks.
 */
TEST(SplashTest, MeetsTheContractOfAnAnimation) {
  static_assert(internal::IsAnimation<Splash>::kValue,
                "Splash is an animation a Player can play");
}

/*!
 * Test that before a step the drop is the 2 x 2 voxels about the central
 * axis, in the top layer.
 */
TEST(SplashTest, StartsAsADropAtTheTop) {
  Splash const splash;
  Frame frame;

  splash.Draw(frame);

  EXPECT_EQ(frame.GetVoxelsX(3, 7), 0x18u);
  EXPECT_EQ(frame.GetVoxelsX(4, 7), 0x18u);
  EXPECT_EQ(frame.GetVoxelsX(3, 6), 0x00u);
}

/*!
 * Test that drawing on a frame lit in full darkens all of it but the drop.
 */
TEST(SplashTest, DarkensWhatItFindsFirst) {
  Splash const splash;
  Frame frame;
  frame.SetVoxels();

  splash.Draw(frame);

  EXPECT_EQ(frame.GetVoxelsX(0, 0), 0x00u);
}

/*!
 * Test that 3 steps bring the drop down to layer 4.
 */
TEST(SplashTest, FallsALayerAStep) {
  Splash splash;
  StepBy(splash, 3u);
  Frame frame;

  splash.Draw(frame);

  EXPECT_EQ(frame.GetVoxelsX(3, 4), 0x18u);
  EXPECT_EQ(frame.GetVoxelsX(3, 5), 0x00u);
}

/*!
 * Test that at step 7, the last of the fall, the drop is in the bottom
 * layer.
 */
TEST(SplashTest, ReachesTheBottomAfter7Steps) {
  Splash splash;
  StepBy(splash, 7u);
  Frame frame;

  splash.Draw(frame);

  EXPECT_EQ(frame.GetVoxelsX(3, 0), 0x18u);
}

/*!
 * Test that step 8, the first after the fall, gives a ring of radius 5 half
 * voxels in the bottom layer, the drop gone.
 */
TEST(SplashTest, SplashesARingAtTheBottom) {
  Splash splash;
  StepBy(splash, 8u);
  Frame frame;

  splash.Draw(frame);

  EXPECT_EQ(frame.GetVoxelsX(2, 0), 0x3Cu);
  EXPECT_EQ(frame.GetVoxelsX(3, 0), 0x24u);
}

/*!
 * Test that step 10, two steps on, spreads the ring to radius 9, out at the
 * edges of the layer.
 */
TEST(SplashTest, SpreadsTheRingOut) {
  Splash splash;
  StepBy(splash, 10u);
  Frame frame;

  splash.Draw(frame);

  EXPECT_EQ(frame.GetVoxelsX(0, 0), 0x7Eu);
  EXPECT_EQ(frame.GetVoxelsX(1, 0), 0xC3u);
}

/*!
 * Test that it is not done at step 10, the last ring.
 */
TEST(SplashTest, IsNotDoneWhileTheRingSpreads) {
  Splash splash;

  StepBy(splash, 10u);

  EXPECT_FALSE(splash.IsDone());
}

/*!
 * Test that step 11 leaves it done and a frame lit in full dark, the ring
 * gone.
 */
TEST(SplashTest, IsDoneAndDarkOnceTheRingIsGone) {
  Splash splash;
  StepBy(splash, 11u);
  Frame frame;
  frame.SetVoxels();

  splash.Draw(frame);

  EXPECT_TRUE(splash.IsDone());
  EXPECT_EQ(frame.GetVoxelsX(0, 0), 0x00u);
  EXPECT_EQ(frame.GetVoxelsX(3, 0), 0x00u);
}

/*!
 * Test that steps past its end leave it done.
 */
TEST(SplashTest, StaysAtItsEnd) {
  Splash splash;
  StepBy(splash, 20u);

  EXPECT_TRUE(splash.IsDone());
}

/*!
 * Test that a step takes 60 ms where it is made with no time of its own.
 */
TEST(SplashTest, StepsEach60Milliseconds) {
  Splash const effect{};

  EXPECT_EQ(effect.GetMillisecondsPerStep(), 60u);
}

/*!
 * Test that a step takes the time it is made with.
 */
TEST(SplashTest, StepsEachTimeItIsMadeWith) {
  Splash const effect{25u};

  EXPECT_EQ(effect.GetMillisecondsPerStep(), 25u);
}

}  // namespace
}  // namespace ledcube
