// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/effect/SloshingWater.h"

#include <gtest/gtest.h>
#include <stdint.h>

#include "ledcube/Frame.h"
#include "ledcube/animation/Animation.h"
#include "ledcube/effect/WaterSurface.h"
#include "test/support/fixtures/unit/ledcube/effect/SloshingWaterFixture.h"
#include "test/support/frames.h"
#include "test/support/stepping.h"

namespace ledcube {
namespace {

/*!
 * Test that SloshingWater has the members a Player calls, of the types
 * Animation.h names, as the compiler checks.
 */
TEST_F(SloshingWaterTest, MeetsTheContractOfAnAnimation) {
  static_assert(internal::IsAnimation<SloshingWater>::value,
                "SloshingWater is an animation a Player can play");
}

/*!
 * Test that a tilt leaves the columns where they are, and so as much further
 * from where they come to rest: 7 half voxels from the middle, at 10 parts
 * each, 70 parts below it on the side that is raised, and 70 above it on the
 * other, as at the step before.
 */
TEST_F(SloshingWaterTest, MovesTheRestOfTheWaterByATilt) {
  internal::Water water{};

  internal::TiltUnder(water, internal::Tilt{0, 0}, internal::Tilt{10, 0});

  EXPECT_EQ(water.heights[3u][7u], -70);
  EXPECT_EQ(water.heights[3u][0u], 70);
  EXPECT_EQ(water.before[3u][7u], -70);
  EXPECT_EQ(water.before[3u][0u], 70);
}

/*!
 * Test that a tilt along both axes counts from the one before: from 10 to 4
 * along x and from 0 to -5 along y, a corner is moved by 7 times 6 and 7 times
 * 5 parts.
 */
TEST_F(SloshingWaterTest, CountsATiltFromTheOneBefore) {
  internal::Water water{};

  internal::TiltUnder(water, internal::Tilt{10, 0}, internal::Tilt{4, -5});

  EXPECT_EQ(water.heights[7u][7u], 77);
  EXPECT_EQ(water.heights[0u][7u], 7);
  EXPECT_EQ(water.heights[0u][0u], -77);
}

/*!
 * Test that it starts level: the lower four layers are full, the others empty.
 */
TEST_F(SloshingWaterTest, StartsLevelAndHalfFull) {
  SloshingWater const effect;
  Frame frame;

  effect.Draw(frame);

  EXPECT_EQ(CountLit(frame), 256u);
  EXPECT_EQ(LitLayers(frame), 0x0Fu);
}

/*!
 * Test that no water is lost or made, but for the rounding to voxels: over 1000
 * steps, some thirteen tilts, the cube is as good as half full.
 */
TEST_F(SloshingWaterTest, KeepsItsWater) {
  SloshingWater effect;

  LitRange const lit{LitOver(effect, 1000u)};

  EXPECT_GE(lit.least, 248u);
  EXPECT_LE(lit.most, 264u);
}

/*!
 * Test that the water lies on the ground, with no gap in a column, in each of
 * 300 steps.
 */
TEST_F(SloshingWaterTest, LeavesNoGapBelowTheWater) {
  SloshingWater effect;
  uint16_t hanging{0u};

  for (uint16_t step{0u}; step < 300u; step++) {
    effect.Step();
    Frame frame;
    effect.Draw(frame);
    hanging = static_cast<uint16_t>(hanging + CountHanging(frame));
  }

  EXPECT_EQ(hanging, 0u);
}

/*!
 * Test that the water sloshes: over 1000 steps it climbs to the top layer, and
 * in the end of a tilt, 75 steps after its start, it lies in fewer layers than
 * it reached.
 */
TEST_F(SloshingWaterTest, ClimbsTheWallsAndSettles) {
  SloshingWater effect;
  Frame seen;

  for (uint16_t step{0u}; step < 975u; step++) {
    effect.Step();
    Frame frame;
    effect.Draw(frame);
    AddLit(seen, frame);
  }
  Frame settled;
  effect.Draw(settled);

  EXPECT_NE(CountLitInLayer(seen, 7u), 0u);
  EXPECT_EQ(CountLitInLayer(settled, 7u), 0u);
}

/*!
 * Test that it is tilted to another side after 75 steps: the wall the water
 * stood highest at is not the one it stands highest at 75 steps later.
 */
TEST_F(SloshingWaterTest, IsTiltedToAnotherSide) {
  SloshingWater effect;
  Frame first;
  Frame second;

  StepBy(effect, 75u);
  effect.Draw(first);
  StepBy(effect, 75u);
  effect.Draw(second);

  EXPECT_GT(CountDiffering(first, second), 64u);
}

/*!
 * Test that it is not done after 1000 steps: it runs on and on.
 */
TEST_F(SloshingWaterTest, IsNeverDone) {
  SloshingWater effect;

  StepBy(effect, 1000u);

  EXPECT_FALSE(effect.IsDone());
}

/*!
 * Test that 50 steps in it draws the same on a frame with every voxel lit as on
 * a dark one.
 */
TEST_F(SloshingWaterTest, DarkensWhatTheFrameHeld) {
  SloshingWater effect;
  StepBy(effect, 50u);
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
TEST_F(SloshingWaterTest, StepsEach40Milliseconds) {
  SloshingWater const effect;

  EXPECT_EQ(effect.GetMillisecondsPerStep(), 40u);
}

/*!
 * Test that a step takes the time it is made with.
 */
TEST_F(SloshingWaterTest, StepsEachTimeItIsMadeWith) {
  SloshingWater const effect{25u};

  EXPECT_EQ(effect.GetMillisecondsPerStep(), 25u);
}

}  // namespace
}  // namespace ledcube
