// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/effect/Gyroscope.h"

#include <gtest/gtest.h>
#include <stdint.h>

#include "ledcube/Frame.h"
#include "ledcube/animation/Animation.h"
#include "test/support/fixtures/unit/ledcube/effect/GyroscopeFixture.h"
#include "test/support/frames.h"
#include "test/support/stepping.h"

namespace ledcube {
namespace {

/*!
 * Test that Gyroscope has the members a Player calls, of the types Animation.h
 * names, as the compiler checks.
 */
TEST_F(GyroscopeTest, MeetsTheContractOfAnAnimation) {
  static_assert(internal::IsAnimation<Gyroscope>::value,
                "Gyroscope is an animation a Player can play");
}

/*!
 * Test that on each step of a round the core of 2 x 2 x 2 voxels is lit, and
 * the outer ring stands upright from the floor to the ceiling: between 20 and
 * 60 voxels in all.
 */
TEST_F(GyroscopeTest, TurnsAboutItsCore) {
  Gyroscope effect;

  for (uint16_t step{0u}; step < 256u; step++) {
    Frame frame;
    effect.Draw(frame);
    for (uint8_t z{3u}; z <= 4u; z++) {
      EXPECT_EQ(CountLitAboutTheAxis(frame, z), 4u) << "step " << step;
    }
    EXPECT_NE(CountLitInLayer(frame, 0u), 0u) << "step " << step;
    EXPECT_NE(CountLitInLayer(frame, 7u), 0u) << "step " << step;
    EXPECT_GE(CountLit(frame), 20u) << "step " << step;
    EXPECT_LE(CountLit(frame), 60u) << "step " << step;
    effect.Step();
  }
}

/*!
 * Test that the outer ring turns: at the start it reaches the faces at x 0 and
 * 7 and neither at y, and a quarter of a turn, 32 steps, later those at y 0 and
 * 7 and neither at x.
 */
TEST_F(GyroscopeTest, TurnsItsOuterRing) {
  Frame const start{SeenAfter<Gyroscope>(0u)};
  Frame const quarter{SeenAfter<Gyroscope>(32u)};

  EXPECT_NE(CountLitAtX(start, 0u), 0u);
  EXPECT_NE(CountLitAtX(start, 7u), 0u);
  EXPECT_EQ(CountLitAtY(start, 0u), 0u);
  EXPECT_EQ(CountLitAtY(start, 7u), 0u);
  EXPECT_EQ(CountLitAtX(quarter, 0u), 0u);
  EXPECT_EQ(CountLitAtX(quarter, 7u), 0u);
  EXPECT_NE(CountLitAtY(quarter, 0u), 0u);
  EXPECT_NE(CountLitAtY(quarter, 7u), 0u);
}

/*!
 * Test that the inner ring turns within the outer one: level at the start,
 * where it reaches y 2 and 6 in layer 4 beside the core, and upright 64 steps
 * later, with the outer ring turned by a half: then nothing is lit at y 2 and
 * 6, but the inner ring passes below the core, in layer 2.
 */
TEST_F(GyroscopeTest, TurnsItsInnerRing) {
  Frame const level{SeenAfter<Gyroscope>(0u)};
  Frame const upright{SeenAfter<Gyroscope>(64u)};

  EXPECT_NE(level.GetVoxelsX(2u, 4u), 0u);
  EXPECT_NE(CountLitAtY(level, 6u) + CountLitAtY(level, 5u), 0u);
  EXPECT_EQ(CountLitAboutTheAxis(level, 2u), 0u);
  EXPECT_NE(CountLitAboutTheAxis(upright, 2u), 0u);
  EXPECT_EQ(CountLitAtY(upright, 1u), 0u);
  EXPECT_EQ(CountLitAtY(upright, 2u), 0u);
  EXPECT_EQ(CountLitAtY(upright, 5u), 0u);
  EXPECT_EQ(CountLitAtY(upright, 6u), 0u);
}

/*!
 * Test that the picture is back at its start after 128 steps, a turn of the
 * outer ring and two and a half of the inner one, and not after half of them.
 */
TEST_F(GyroscopeTest, StartsAnewAfterARound) {
  Frame const start{SeenAfter<Gyroscope>(0u)};

  EXPECT_EQ(CountDiffering(start, SeenAfter<Gyroscope>(128u)), 0u);
  EXPECT_NE(CountDiffering(start, SeenAfter<Gyroscope>(64u)), 0u);
}

/*!
 * Test that it is not done after 1000 steps: it runs on and on.
 */
TEST_F(GyroscopeTest, IsNeverDone) {
  Gyroscope effect;

  StepBy(effect, 1000u);

  EXPECT_FALSE(effect.IsDone());
}

/*!
 * Test that 30 steps in it draws the same on a frame with every voxel lit as on
 * a dark one.
 */
TEST_F(GyroscopeTest, DarkensWhatTheFrameHeld) {
  Gyroscope effect;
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
TEST_F(GyroscopeTest, StepsEach40Milliseconds) {
  Gyroscope const effect;

  EXPECT_EQ(effect.GetMillisecondsPerStep(), 40u);
}

/*!
 * Test that a step takes the time it is made with.
 */
TEST_F(GyroscopeTest, StepsEachTimeItIsMadeWith) {
  Gyroscope const effect{25u};

  EXPECT_EQ(effect.GetMillisecondsPerStep(), 25u);
}

}  // namespace
}  // namespace ledcube
