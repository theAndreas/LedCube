// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/effect/HotAirBalloon.h"

#include <gtest/gtest.h>
#include <stdint.h>

#include "ledcube/Frame.h"
#include "ledcube/animation/Animation.h"
#include "test/support/fixtures/unit/ledcube/effect/HotAirBalloonFixture.h"
#include "test/support/frames.h"
#include "test/support/stepping.h"

namespace ledcube {
namespace {

/*!
 * Test that HotAirBalloon has the members a Player calls, of the types
 * Animation.h names, as the compiler checks.
 */
TEST_F(HotAirBalloonTest, MeetsTheContractOfAnAnimation) {
  static_assert(internal::IsAnimation<HotAirBalloon>::value,
                "HotAirBalloon is an animation a Player can play");
}

/*!
 * Test that it rises and sinks: its basket hangs in layer 1 at first, in layer
 * 2 at step 64, and on the floor at step 192.
 */
TEST_F(HotAirBalloonTest, RisesAndSinks) {
  EXPECT_EQ(CountLitAboutTheAxis(SeenAfter<HotAirBalloon>(8u), 1u), 4u);
  EXPECT_EQ(CountLitAboutTheAxis(SeenAfter<HotAirBalloon>(64u), 2u), 4u);
  EXPECT_EQ(CountLitAboutTheAxis(SeenAfter<HotAirBalloon>(64u), 1u), 0u);
  EXPECT_EQ(CountLitAboutTheAxis(SeenAfter<HotAirBalloon>(192u), 0u), 4u);
  EXPECT_EQ(CountLitAboutTheAxis(SeenAfter<HotAirBalloon>(192u), 1u), 0u);
}

/*!
 * Test that the balloon rises and sinks with the basket: it reaches the top
 * layer at step 64, and stays below it at step 192.
 */
TEST_F(HotAirBalloonTest, TakesTheBalloonAlong) {
  EXPECT_NE(CountLitInLayer(SeenAfter<HotAirBalloon>(64u), 7u), 0u);
  EXPECT_EQ(CountLitInLayer(SeenAfter<HotAirBalloon>(192u), 7u), 0u);
}

/*!
 * Test that its burner flares between the basket and the balloon while it
 * rises, 8 steps in 16, and not while it sinks.
 */
TEST_F(HotAirBalloonTest, FlaresWhileItRises) {
  EXPECT_EQ(CountLitAboutTheAxis(SeenAfter<HotAirBalloon>(0u), 2u), 4u);
  EXPECT_EQ(CountLitAboutTheAxis(SeenAfter<HotAirBalloon>(8u), 2u), 0u);
  EXPECT_EQ(CountLitAboutTheAxis(SeenAfter<HotAirBalloon>(16u), 2u), 4u);
  EXPECT_EQ(CountLitAboutTheAxis(SeenAfter<HotAirBalloon>(128u), 2u), 0u);
}

/*!
 * Test that the balloon is a ball above the basket: widest in its middle layer,
 * narrower above and below, and clear of the side faces.
 */
TEST_F(HotAirBalloonTest, IsABallAboveTheBasket) {
  Frame const start{SeenAfter<HotAirBalloon>(0u)};

  EXPECT_GT(CountLitInLayer(start, 5u), CountLitInLayer(start, 3u));
  EXPECT_GT(CountLitInLayer(start, 5u), CountLitInLayer(start, 7u));
  EXPECT_NE(CountLitInLayer(start, 7u), 0u);
  EXPECT_EQ(CountLitAtX(start, 7u), CountLitInRowOfTheFloor(start, 7u));
}

/*!
 * Test that the hills run by along x: each 8 steps those on the floor are a
 * voxel further, and what left at one side comes back at the other.
 */
TEST_F(HotAirBalloonTest, FliesOverHills) {
  Frame const start{SeenAfter<HotAirBalloon>(0u)};
  Frame const later{SeenAfter<HotAirBalloon>(8u)};

  EXPECT_NE(CountLitInLayer(start, 0u), 0u);
  EXPECT_LT(CountLitInLayer(start, 0u), 32u);
  EXPECT_NE(CountInBoth(start, later, 0u), CountLitInLayer(start, 0u));
  for (uint8_t x{0u}; x < kLedsPerSide; x++) {
    auto const next{static_cast<uint8_t>((x + 1u) % kLedsPerSide)};
    EXPECT_EQ(CountLitInRowOfTheFloor(later, x),
              CountLitInRowOfTheFloor(start, next))
        << "x " << int{x};
  }
}

/*!
 * Test that it shows its start again after 256 steps.
 */
TEST_F(HotAirBalloonTest, StartsAnewAfterARound) {
  Frame const start{SeenAfter<HotAirBalloon>(0u)};

  EXPECT_EQ(CountDiffering(start, SeenAfter<HotAirBalloon>(256u)), 0u);
}

/*!
 * Test that it is not done after 1000 steps: it runs on and on.
 */
TEST_F(HotAirBalloonTest, IsNeverDone) {
  HotAirBalloon effect;

  StepBy(effect, 1000u);

  EXPECT_FALSE(effect.IsDone());
}

/*!
 * Test that 30 steps in it draws the same on a frame with every voxel lit as on
 * a dark one.
 */
TEST_F(HotAirBalloonTest, DarkensWhatTheFrameHeld) {
  HotAirBalloon effect;
  StepBy(effect, 30u);
  Frame dark;
  Frame lit;
  lit.SetVoxels();

  effect.Draw(dark);
  effect.Draw(lit);

  EXPECT_NE(CountLit(dark), 0u);
  EXPECT_EQ(CountDiffering(dark, lit), 0u);
}

/*!
 * Test that a step takes 40 ms where it is made with no time of its own.
 */
TEST_F(HotAirBalloonTest, StepsEach40Milliseconds) {
  HotAirBalloon const effect;

  EXPECT_EQ(effect.GetMillisecondsPerStep(), 40u);
}

/*!
 * Test that a step takes the time it is made with.
 */
TEST_F(HotAirBalloonTest, StepsEachTimeItIsMadeWith) {
  HotAirBalloon const effect{25u};

  EXPECT_EQ(effect.GetMillisecondsPerStep(), 25u);
}

}  // namespace
}  // namespace ledcube
