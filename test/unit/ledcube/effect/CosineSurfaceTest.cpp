// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/effect/CosineSurface.h"

#include <gtest/gtest.h>
#include <stdint.h>

#include "ledcube/Frame.h"
#include "ledcube/animation/Animation.h"
#include "test/support/fixtures/unit/ledcube/effect/CosineSurfaceFixture.h"

namespace ledcube {
namespace {

/*!
 * Test that it has, where the compiler checks it, the members a Player calls,
 * of the types Animation.h names.
 */
TEST(CosineSurfaceTest, MeetsTheContractOfAnAnimation) {
  static_assert(internal::IsAnimation<CosineSurface>::kValue,
                "CosineSurface is an animation a Player can play");
}

/*!
 * Test that at the corner before a step, where both cosines are 1, the column's
 * top is lit.
 */
TEST(CosineSurfaceTest, LightsTheTopOfTheColumnAtTheCorner) {
  CosineSurface const surface;
  Frame frame;

  surface.Draw(frame);

  EXPECT_EQ(frame.GetVoxelsZ(0, 0), 0x80u);
}

/*!
 * Test that the column (4, 4), half a turn on, where both cosines are -1, has
 * its bottom lit.
 */
TEST(CosineSurfaceTest, LightsTheBottomHalfAWaveAway) {
  CosineSurface const surface;
  Frame frame;

  surface.Draw(frame);

  EXPECT_EQ(frame.GetVoxelsZ(4, 4), 0x01u);
}

/*!
 * Test that the column (2, 0), where one cosine is 1 and the other 0, is lit in
 * layer 5: (127 + 254) * 7 / 508 = 5.25.
 */
TEST(CosineSurfaceTest, LightsAColumnAtTheSumOfItsCosines) {
  CosineSurface const surface;
  Frame frame;

  surface.Draw(frame);

  EXPECT_EQ(frame.GetVoxelsZ(2, 0), 0x20u);
}

/*!
 * Test that of a frame lit in full one voxel a column stays lit: at x 1 and y 6
 * the cosines are 90 and 0, (90 + 254) * 7 / 508 = 4.74, rounded to layer 5.
 */
TEST(CosineSurfaceTest, LightsOneVoxelAColumnOnWhatItDarkened) {
  CosineSurface const surface;
  Frame frame;
  frame.SetVoxels();

  surface.Draw(frame);

  EXPECT_EQ(frame.GetVoxelsZ(1, 6), 0x20u);
}

/*!
 * Test that 16 steps move the wave a quarter of a turn on, not three quarters:
 * at x 2 and y 0 the cosines are -1 and 0, (-127 + 254) * 7 / 508 = 1.75,
 * layer 2; three quarters would give 1 and 0, layer 5.
 */
TEST(CosineSurfaceTest, MovesTheWaveOnAQuarterTurnIn16Steps) {
  CosineSurface surface;
  StepBy(surface, 16u);
  Frame frame;

  surface.Draw(frame);

  EXPECT_EQ(frame.GetVoxelsZ(2, 0), 0x04u);
}

/*!
 * Test that the corner a quarter of a turn on, both cosines 0, halfway between
 * bottom and top, 3.5, rounds up, to layer 4.
 */
TEST(CosineSurfaceTest, RoundsTheMiddleUp) {
  CosineSurface surface;
  StepBy(surface, 16u);
  Frame frame;

  surface.Draw(frame);

  EXPECT_EQ(frame.GetVoxelsZ(0, 0), 0x10u);
}

/*!
 * Test that a surface runs on and on, never done: its end is the Playlist's
 * seconds.
 */
TEST(CosineSurfaceTest, IsNeverDone) {
  static_assert(!CosineSurface::IsDone(), "a surface runs on");
  EXPECT_FALSE(CosineSurface::IsDone());
}

/*!
 * Test that a step takes 20 ms where it is made with no time of its own.
 */
TEST(CosineSurfaceTest, StepsEach20Milliseconds) {
  CosineSurface const effect{};

  EXPECT_EQ(effect.GetMillisecondsPerStep(), 20u);
}

/*!
 * Test that a step takes the time it is made with.
 */
TEST(CosineSurfaceTest, StepsEachTimeItIsMadeWith) {
  CosineSurface const effect{25u};

  EXPECT_EQ(effect.GetMillisecondsPerStep(), 25u);
}

}  // namespace
}  // namespace ledcube
