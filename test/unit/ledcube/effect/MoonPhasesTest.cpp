// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/effect/MoonPhases.h"

#include <gtest/gtest.h>
#include <stdint.h>

#include "ledcube/Frame.h"
#include "ledcube/animation/Animation.h"
#include "test/support/fixtures/unit/ledcube/effect/MoonPhasesFixture.h"
#include "test/support/frames.h"
#include "test/support/stepping.h"

namespace ledcube {
namespace {

/*!
 * Test that MoonPhases has the members a Player calls, of the types Animation.h
 * names, as the compiler checks.
 */
TEST_F(MoonPhasesTest, MeetsTheContractOfAnAnimation) {
  static_assert(internal::IsAnimation<MoonPhases>::value,
                "MoonPhases is an animation a Player can play");
}

/*!
 * Test that the moon waxes from the right: at the start only seven stars are
 * lit, after a quarter of a month, 32 steps, the right half of the ball and no
 * voxel of the left one, and after half a month the whole ball of 280 voxels.
 */
TEST_F(MoonPhasesTest, WaxesFromTheRight) {
  Frame const new_moon{SeenAfter<MoonPhases>(0u)};
  Frame const half_moon{SeenAfter<MoonPhases>(32u)};
  Frame const full_moon{SeenAfter<MoonPhases>(64u)};

  EXPECT_EQ(CountLit(new_moon), 7u);
  EXPECT_EQ(CountOfTheMoon(half_moon, 0u), 0u);
  EXPECT_EQ(CountOfTheMoon(half_moon, 4u), 140u);
  EXPECT_EQ(CountOfTheMoon(full_moon, 0u), 140u);
  EXPECT_EQ(CountOfTheMoon(full_moon, 4u), 140u);
}

/*!
 * Test that the moon wanes from the right too: after three quarters of a month
 * the left half of the ball is lit alone, and after a month none of it.
 */
TEST_F(MoonPhasesTest, WanesFromTheRight) {
  Frame const half_moon{SeenAfter<MoonPhases>(96u)};
  Frame const new_moon{SeenAfter<MoonPhases>(128u)};

  EXPECT_EQ(CountOfTheMoon(half_moon, 0u), 140u);
  EXPECT_EQ(CountOfTheMoon(half_moon, 4u), 0u);
  EXPECT_EQ(CountLit(new_moon), 7u);
}

/*!
 * Test that the young moon is a crescent: after 16 steps its edge at the right
 * is lit from the top to the bottom, and the farther it is from the middle
 * layer the nearer the shadow reaches to the axis.
 */
TEST_F(MoonPhasesTest, ShowsACrescent) {
  Frame const crescent{SeenAfter<MoonPhases>(16u)};

  EXPECT_EQ(crescent.GetVoxelsX(3u, 0u), 0x20u);
  EXPECT_EQ(crescent.GetVoxelsX(3u, 1u), 0x40u);
  EXPECT_EQ(crescent.GetVoxelsX(3u, 3u), 0x80u);
  EXPECT_EQ(crescent.GetVoxelsX(3u, 4u), 0x80u);
  EXPECT_EQ(crescent.GetVoxelsX(3u, 7u), 0x20u);
}

/*!
 * Test that the stars twinkle: of the eight in the corners of the cube one is
 * out, the next one each 6 steps, and the first again after 48.
 */
TEST_F(MoonPhasesTest, LetsTheStarsTwinkle) {
  EXPECT_EQ(StarOutIn(SeenAfter<MoonPhases>(0u)), "x0 y0 z0");
  EXPECT_EQ(StarOutIn(SeenAfter<MoonPhases>(5u)), "x0 y0 z0");
  EXPECT_EQ(StarOutIn(SeenAfter<MoonPhases>(6u)), "x7 y0 z0");
  EXPECT_EQ(StarOutIn(SeenAfter<MoonPhases>(12u)), "x0 y7 z0");
  EXPECT_EQ(StarOutIn(SeenAfter<MoonPhases>(24u)), "x0 y0 z7");
  EXPECT_EQ(StarOutIn(SeenAfter<MoonPhases>(47u)), "x7 y7 z7");
  EXPECT_EQ(StarOutIn(SeenAfter<MoonPhases>(48u)), "x0 y0 z0");
}

/*!
 * Test that it is not done after 1000 steps: it runs on and on.
 */
TEST_F(MoonPhasesTest, IsNeverDone) {
  MoonPhases effect;

  StepBy(effect, 1000u);

  EXPECT_FALSE(effect.IsDone());
}

/*!
 * Test that 20 steps in it draws the same on a frame with every voxel lit as on
 * a dark one.
 */
TEST_F(MoonPhasesTest, DarkensWhatTheFrameHeld) {
  MoonPhases effect;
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
 * Test that a step takes 80 ms where it is made with no time of its own.
 */
TEST_F(MoonPhasesTest, StepsEach80Milliseconds) {
  MoonPhases const effect;

  EXPECT_EQ(effect.GetMillisecondsPerStep(), 80u);
}

/*!
 * Test that a step takes the time it is made with.
 */
TEST_F(MoonPhasesTest, StepsEachTimeItIsMadeWith) {
  MoonPhases const effect{25u};

  EXPECT_EQ(effect.GetMillisecondsPerStep(), 25u);
}

}  // namespace
}  // namespace ledcube
