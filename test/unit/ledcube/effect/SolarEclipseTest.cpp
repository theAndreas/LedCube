// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/effect/SolarEclipse.h"

#include <gtest/gtest.h>
#include <stdint.h>

#include "ledcube/Frame.h"
#include "ledcube/animation/Animation.h"
#include "test/support/fixtures/unit/ledcube/effect/SolarEclipseFixture.h"
#include "test/support/frames.h"
#include "test/support/stepping.h"

namespace ledcube {
namespace {

/*!
 * Test that SolarEclipse has the members a Player calls, of the types
 * Animation.h names, as the compiler checks.
 */
TEST_F(SolarEclipseTest, MeetsTheContractOfAnAnimation) {
  static_assert(internal::IsAnimation<SolarEclipse>::value,
                "SolarEclipse is an animation a Player can play");
}

/*!
 * Test that the moon covers the sun from the side at x 0 on and lets it go
 * again from there: the disc of 4 voxels is whole until step 70, and a column
 * of it is dark for each 12 steps more, until none is left at step 106. After
 * the totality it comes back from x 2 on, from step 196, and is whole at step
 * 232.
 */
TEST_F(SolarEclipseTest, CoversTheSunBiteByBite) {
  EXPECT_EQ(WidthOfTheSun(SeenAfter<SolarEclipse>(0u)), 0x3Cu);
  EXPECT_EQ(WidthOfTheSun(SeenAfter<SolarEclipse>(69u)), 0x3Cu);
  EXPECT_EQ(WidthOfTheSun(SeenAfter<SolarEclipse>(82u)), 0x30u);
  EXPECT_EQ(WidthOfTheSun(SeenAfter<SolarEclipse>(94u)), 0x20u);
  EXPECT_EQ(WidthOfTheSun(SeenAfter<SolarEclipse>(105u)), 0x20u);
  EXPECT_EQ(WidthOfTheSun(SeenAfter<SolarEclipse>(106u)), 0u);
  EXPECT_EQ(WidthOfTheSun(SeenAfter<SolarEclipse>(195u)), 0u);
  EXPECT_EQ(WidthOfTheSun(SeenAfter<SolarEclipse>(196u)), 0x04u);
  EXPECT_EQ(WidthOfTheSun(SeenAfter<SolarEclipse>(208u)), 0x0Cu);
  EXPECT_EQ(WidthOfTheSun(SeenAfter<SolarEclipse>(232u)), 0x3Cu);
}

/*!
 * Test that the bite is round: at step 82 the moon has left 2 voxels of the
 * middle rows of the sun, and 1 of the row at its edge.
 */
TEST_F(SolarEclipseTest, BitesInARound) {
  Frame const bitten{SeenAfter<SolarEclipse>(82u)};

  EXPECT_EQ(CountLit(SeenAfter<SolarEclipse>(0u)), 56u);
  EXPECT_EQ(CountLit(SeenAfter<SolarEclipse>(70u)), 44u);
  EXPECT_EQ(CountLit(bitten), 28u);
  EXPECT_EQ(bitten.GetVoxelsX(2u, 2u), 0x10u);
  EXPECT_EQ(bitten.GetVoxelsX(2u, 3u), 0x30u);
}

/*!
 * Test that the corona alone is left while the sun is covered, from step 106 to
 * 196: a ring about a dark moon of 4 voxels, in the planes y 3 and 4.
 */
TEST_F(SolarEclipseTest, LeavesTheCorona) {
  Frame const corona{SeenAfter<SolarEclipse>(108u)};

  for (uint8_t const y : {uint8_t{3u}, uint8_t{4u}}) {
    EXPECT_EQ(PictureOfTheCorona(corona, y), "00 3C 42 42 42 42 3C 00");
  }
  EXPECT_EQ(CountLit(corona), 32u);
  EXPECT_EQ(PictureOfTheCorona(SeenAfter<SolarEclipse>(105u), 3u),
            "00 00 20 20 20 20 00 00");
}

/*!
 * Test that the corona flickers: it is wide and narrow by turns, 9 steps each.
 */
TEST_F(SolarEclipseTest, LetsTheCoronaFlicker) {
  EXPECT_EQ(PictureOfTheCorona(SeenAfter<SolarEclipse>(116u), 3u),
            "00 3C 42 42 42 42 3C 00");
  EXPECT_EQ(PictureOfTheCorona(SeenAfter<SolarEclipse>(117u), 3u),
            "3C 7E C3 C3 C3 C3 7E 3C");
  EXPECT_EQ(PictureOfTheCorona(SeenAfter<SolarEclipse>(125u), 3u),
            "3C 7E C3 C3 C3 C3 7E 3C");
  EXPECT_EQ(PictureOfTheCorona(SeenAfter<SolarEclipse>(126u), 3u),
            "00 3C 42 42 42 42 3C 00");
}

/*!
 * Test that it is back at its start after 256 steps.
 */
TEST_F(SolarEclipseTest, StartsAnewAfterARound) {
  EXPECT_EQ(CountDiffering(SeenAfter<SolarEclipse>(0u),
                           SeenAfter<SolarEclipse>(256u)),
            0u);
}

/*!
 * Test that it is not done after 1000 steps: it runs on and on.
 */
TEST_F(SolarEclipseTest, IsNeverDone) {
  SolarEclipse effect;

  StepBy(effect, 1000u);

  EXPECT_FALSE(effect.IsDone());
}

/*!
 * Test that 20 steps in it draws the same on a frame with every voxel lit as on
 * a dark one.
 */
TEST_F(SolarEclipseTest, DarkensWhatTheFrameHeld) {
  SolarEclipse effect;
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
 * Test that a step takes 50 ms where it is made with no time of its own.
 */
TEST_F(SolarEclipseTest, StepsEach50Milliseconds) {
  SolarEclipse const effect;

  EXPECT_EQ(effect.GetMillisecondsPerStep(), 50u);
}

/*!
 * Test that a step takes the time it is made with.
 */
TEST_F(SolarEclipseTest, StepsEachTimeItIsMadeWith) {
  SolarEclipse const effect{25u};

  EXPECT_EQ(effect.GetMillisecondsPerStep(), 25u);
}

}  // namespace
}  // namespace ledcube
