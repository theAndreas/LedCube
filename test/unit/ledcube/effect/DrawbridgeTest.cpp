// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/effect/Drawbridge.h"

#include <gtest/gtest.h>
#include <stdint.h>

#include "ledcube/Frame.h"
#include "ledcube/animation/Animation.h"
#include "test/support/fixtures/unit/ledcube/effect/DrawbridgeFixture.h"
#include "test/support/frames.h"
#include "test/support/stepping.h"

namespace ledcube {
namespace {

/*!
 * Test that Drawbridge has the members a Player calls, of the types Animation.h
 * names, as the compiler checks.
 */
TEST_F(DrawbridgeTest, MeetsTheContractOfAnAnimation) {
  static_assert(internal::IsAnimation<Drawbridge>::value,
                "Drawbridge is an animation a Player can play");
}

/*!
 * Test that the bridge stands upright for 32 steps, is let down over the moat
 * within 48 more, and is drawn up again from step 208 on.
 */
TEST_F(DrawbridgeTest, IsLetDownAndDrawnUp) {
  EXPECT_EQ(EndOfTheBridge(SeenAfter<Drawbridge>(0u)), "2 7");
  EXPECT_EQ(EndOfTheBridge(SeenAfter<Drawbridge>(32u)), "2 7");
  EXPECT_EQ(EndOfTheBridge(SeenAfter<Drawbridge>(56u)), "6 6");
  EXPECT_EQ(EndOfTheBridge(SeenAfter<Drawbridge>(80u)), "7 2");
  EXPECT_EQ(EndOfTheBridge(SeenAfter<Drawbridge>(208u)), "7 2");
  EXPECT_EQ(EndOfTheBridge(SeenAfter<Drawbridge>(232u)), "6 6");
  EXPECT_EQ(EndOfTheBridge(SeenAfter<Drawbridge>(255u)), "2 7");
}

/*!
 * Test that the bridge is 4 voxels wide, and lies on the bank where it is down.
 */
TEST_F(DrawbridgeTest, ReachesTheBank) {
  Frame const down{SeenAfter<Drawbridge>(80u)};

  for (uint8_t y{2u}; y <= 5u; y++) {
    EXPECT_EQ(down.GetVoxelsX(y, 2u), 0xFFu) << "y " << int{y};
  }
  EXPECT_EQ(down.GetVoxelsY(7u, 1u), 0xFFu);
}

/*!
 * Test that a chain on each side joins the top of the gate to the end of the
 * bridge, seen where it is down and where it is halfway.
 */
TEST_F(DrawbridgeTest, HangsOnItsChains) {
  Frame const down{SeenAfter<Drawbridge>(80u)};
  Frame const halfway{SeenAfter<Drawbridge>(56u)};

  for (uint8_t const y : {uint8_t{2u}, uint8_t{5u}}) {
    EXPECT_EQ(PictureOfTheSide(down, y), "02 04 08 30 40") << "y " << int{y};
    EXPECT_EQ(halfway.GetVoxelsX(y, 7u), 0x0Eu) << "y " << int{y};
    EXPECT_EQ(halfway.GetVoxelsX(y, 6u), 0x70u) << "y " << int{y};
  }
}

/*!
 * Test that the rider crosses the bridge from the bank through the gate: none
 * is there until the bridge is down, at step 80, and at step 176, 96 steps
 * later, the rider is gone.
 */
TEST_F(DrawbridgeTest, LetsTheRiderCross) {
  EXPECT_EQ(PlaceOfTheRider(SeenAfter<Drawbridge>(80u)), 0u);
  EXPECT_EQ(PlaceOfTheRider(SeenAfter<Drawbridge>(90u)), 0x80u);
  EXPECT_EQ(PlaceOfTheRider(SeenAfter<Drawbridge>(120u)), 0x10u);
  EXPECT_EQ(PlaceOfTheRider(SeenAfter<Drawbridge>(157u)), 0x01u);
  EXPECT_EQ(PlaceOfTheRider(SeenAfter<Drawbridge>(167u)), 0u);
  EXPECT_EQ(SeenAfter<Drawbridge>(90u).GetVoxelsX(3u, 3u), 0x80u);
  EXPECT_EQ(SeenAfter<Drawbridge>(120u).GetVoxelsX(3u, 3u), 0x30u);
  EXPECT_EQ(SeenAfter<Drawbridge>(167u).GetVoxelsX(3u, 3u), 0x01u);
  EXPECT_EQ(SeenAfter<Drawbridge>(176u).GetVoxelsX(3u, 3u), 0u);
}

/*!
 * Test that the water of the moat drifts by a voxel each 8 steps, in crests
 * with dark rows between them.
 */
TEST_F(DrawbridgeTest, LetsTheMoatFlow) {
  EXPECT_EQ(SeenAfter<Drawbridge>(0u).GetVoxelsY(3u, 0u), 0xEEu);
  EXPECT_EQ(SeenAfter<Drawbridge>(7u).GetVoxelsY(3u, 0u), 0xEEu);
  EXPECT_EQ(SeenAfter<Drawbridge>(8u).GetVoxelsY(3u, 0u), 0x77u);
  EXPECT_EQ(SeenAfter<Drawbridge>(8u).GetVoxelsY(5u, 0u), 0x77u);
  EXPECT_EQ(SeenAfter<Drawbridge>(8u).GetVoxelsY(4u, 0u), 0u);
}

/*!
 * Test that the two towers of the gate stand at x 0 and 1 from the floor to
 * layer 6, with the way through between them.
 */
TEST_F(DrawbridgeTest, StandsBetweenItsTowers) {
  Frame const frame{SeenAfter<Drawbridge>(0u)};

  for (uint8_t z{0u}; z <= 6u; z++) {
    uint8_t const row{frame.GetVoxelsY(0u, z)};
    EXPECT_EQ(row, (z == 2u) ? 0xFFu : 0xC3u) << "z " << int{z};
    EXPECT_EQ(frame.GetVoxelsY(1u, z), row) << "z " << int{z};
  }
  EXPECT_EQ(frame.GetVoxelsY(0u, 7u), 0u);
}

/*!
 * Test that it is not done after 1000 steps: it runs on and on.
 */
TEST_F(DrawbridgeTest, IsNeverDone) {
  Drawbridge effect;

  StepBy(effect, 1000u);

  EXPECT_FALSE(effect.IsDone());
}

/*!
 * Test that 20 steps in it draws the same on a frame with every voxel lit as on
 * a dark one.
 */
TEST_F(DrawbridgeTest, DarkensWhatTheFrameHeld) {
  Drawbridge effect;
  StepBy(effect, 20u);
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
TEST_F(DrawbridgeTest, StepsEach40Milliseconds) {
  Drawbridge const effect;

  EXPECT_EQ(effect.GetMillisecondsPerStep(), 40u);
}

/*!
 * Test that a step takes the time it is made with.
 */
TEST_F(DrawbridgeTest, StepsEachTimeItIsMadeWith) {
  Drawbridge const effect{25u};

  EXPECT_EQ(effect.GetMillisecondsPerStep(), 25u);
}

}  // namespace
}  // namespace ledcube
