// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/effect/WaterWheel.h"

#include <gtest/gtest.h>
#include <stdint.h>

#include "ledcube/Frame.h"
#include "ledcube/animation/Animation.h"
#include "test/support/fixtures/unit/ledcube/effect/WaterWheelFixture.h"
#include "test/support/frames.h"
#include "test/support/stepping.h"

namespace ledcube {
namespace {

/*!
 * Test that WaterWheel has the members a Player calls, of the types Animation.h
 * names, as the compiler checks.
 */
TEST_F(WaterWheelTest, MeetsTheContractOfAnAnimation) {
  static_assert(internal::IsAnimation<WaterWheel>::value,
                "WaterWheel is an animation a Player can play");
}

/*!
 * Test that the water runs on by a voxel a step, seen by the gap in every
 * fourth voxel of it.
 *
 * - Along the ceiling the gaps go from x 0 and 4 to x 1 and 5.
 * - Beside the wheel they fall from the layers 6 and 2 to 5 and 1.
 * - Along the floor they come back from x 5 and 1 to x 4 and 0.
 */
TEST_F(WaterWheelTest, LetsTheWaterRun) {
  Frame const start{SeenAfter<WaterWheel>(0u)};
  Frame const later{SeenAfter<WaterWheel>(1u)};

  EXPECT_EQ(start.GetVoxelsX(2u, 7u), 0xEEu);
  EXPECT_EQ(later.GetVoxelsX(2u, 7u), 0xDDu);
  // The top layer is bit 0 of a column.
  EXPECT_EQ(GlyphColumnAt(start, 7u, 2u), 0xDDu);
  EXPECT_EQ(GlyphColumnAt(later, 7u, 2u), 0xBBu);
  EXPECT_EQ(start.GetVoxelsX(2u, 0u), 0xDDu);
  EXPECT_EQ(later.GetVoxelsX(2u, 0u), 0xEEu);
}

/*!
 * Test that the water is 4 voxels wide, at y 2 to 5, on each step of a round.
 */
TEST_F(WaterWheelTest, RunsInFourRows) {
  WaterWheel effect;

  for (uint8_t step{0u}; step < 16u; step++) {
    Frame frame;
    effect.Draw(frame);
    for (uint8_t y{2u}; y <= 5u; y++) {
      EXPECT_EQ(frame.GetVoxelsX(y, 7u), frame.GetVoxelsX(2u, 7u))
          << "step " << int{step};
    }
    EXPECT_EQ(CountLitAtY(frame, 1u), 0u) << "step " << int{step};
    EXPECT_EQ(CountLitAtY(frame, 6u), 0u) << "step " << int{step};
    EXPECT_EQ(CountLitInLayer(frame, 7u), 24u) << "step " << int{step};
    effect.Step();
  }
}

/*!
 * Test that the wheel turns with the water that falls on it: its paddle at x 6
 * goes from layer 4 to layer 3 on a step, in both of its rows.
 */
TEST_F(WaterWheelTest, TurnsTheWheelWithTheWater) {
  Frame const start{SeenAfter<WaterWheel>(0u)};
  Frame const later{SeenAfter<WaterWheel>(1u)};

  for (uint8_t y{3u}; y <= 4u; y++) {
    EXPECT_NE(start.GetVoxel(6u, y, 4u), 0u) << "y " << int{y};
    EXPECT_EQ(start.GetVoxel(6u, y, 3u), 0u) << "y " << int{y};
    EXPECT_EQ(later.GetVoxel(6u, y, 4u), 0u) << "y " << int{y};
    EXPECT_NE(later.GetVoxel(6u, y, 3u), 0u) << "y " << int{y};
  }
}

/*!
 * Test that the picture is back at its start after half a turn of the wheel, 16
 * steps, as its paddles lie opposite each other, and not after 8.
 */
TEST_F(WaterWheelTest, StartsAnewAfterHalfATurn) {
  Frame const start{SeenAfter<WaterWheel>(0u)};

  EXPECT_EQ(CountDiffering(start, SeenAfter<WaterWheel>(16u)), 0u);
  EXPECT_NE(CountDiffering(start, SeenAfter<WaterWheel>(8u)), 0u);
}

/*!
 * Test that it is not done after 1000 steps: it runs on and on.
 */
TEST_F(WaterWheelTest, IsNeverDone) {
  WaterWheel effect;

  StepBy(effect, 1000u);

  EXPECT_FALSE(effect.IsDone());
}

/*!
 * Test that 5 steps in it draws the same on a frame with every voxel lit as on
 * a dark one.
 */
TEST_F(WaterWheelTest, DarkensWhatTheFrameHeld) {
  WaterWheel effect;
  StepBy(effect, 5u);
  Frame dark;
  Frame lit;
  lit.SetVoxels();

  effect.Draw(dark);
  effect.Draw(lit);

  EXPECT_NE(CountLit(dark), 0u);
  EXPECT_EQ(CountDiffering(dark, lit), 0u);
}

/*!
 * Test that a step takes 80 ms where it is made with no time of its own.
 */
TEST_F(WaterWheelTest, StepsEach80Milliseconds) {
  WaterWheel const effect;

  EXPECT_EQ(effect.GetMillisecondsPerStep(), 80u);
}

/*!
 * Test that a step takes the time it is made with.
 */
TEST_F(WaterWheelTest, StepsEachTimeItIsMadeWith) {
  WaterWheel const effect{25u};

  EXPECT_EQ(effect.GetMillisecondsPerStep(), 25u);
}

}  // namespace
}  // namespace ledcube
