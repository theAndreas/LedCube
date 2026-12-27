// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/effect/WaterSurface.h"

#include <gtest/gtest.h>
#include <stdint.h>
#include <utl/bit.h>

#include "ledcube/Frame.h"
#include "ledcube/animation/Animation.h"
#include "test/support/fixtures/unit/ledcube/effect/WaterSurfaceFixture.h"
#include "test/support/frames.h"
#include "test/support/stepping.h"

namespace ledcube {
namespace {

/*!
 * Test that WaterSurface has the members a Player calls, of the types
 * Animation.h names, as the compiler checks.
 */
TEST_F(WaterSurfaceTest, MeetsTheContractOfAnAnimation) {
  static_assert(internal::IsAnimation<WaterSurface>::value,
                "WaterSurface is an animation a Player can play");
}

/*!
 * Test that a dent spreads: the column let go rises to its level, and each of
 * the four at its sides sinks by a quarter of the dent, those on its diagonals
 * not yet.
 */
TEST_F(WaterSurfaceTest, SpreadsADentToItsSides) {
  internal::Water water{HeldAt(Voxel{3u, 2u, 0u}, -320)};

  internal::MoveOn(water);

  EXPECT_EQ(water.heights[2u][3u], 0);
  EXPECT_EQ(water.heights[2u][2u], -78);
  EXPECT_EQ(water.heights[2u][4u], -78);
  EXPECT_EQ(water.heights[1u][3u], -78);
  EXPECT_EQ(water.heights[3u][3u], -78);
  EXPECT_EQ(water.heights[1u][2u], 0);
  EXPECT_EQ(water.before[2u][3u], -320);
}

/*!
 * Test that a wave turns back at the walls: a dent in a corner, where two sides
 * are walls, keeps half of its depth for them.
 */
TEST_F(WaterSurfaceTest, TurnsAWaveBackAtTheWalls) {
  internal::Water water{HeldAt(Voxel{0u, 7u, 0u}, -320)};

  internal::MoveOn(water);

  EXPECT_EQ(water.heights[7u][0u], -155);
  EXPECT_EQ(water.heights[7u][1u], -78);
  EXPECT_EQ(water.heights[6u][0u], -78);
}

/*!
 * Test that a wave stays within the cube, 3.5 voxels, 448 parts, above the
 * level at rest and as far below, however fast it moves.
 */
TEST_F(WaterSurfaceTest, KeepsAWaveWithinTheCube) {
  internal::Water rising{RisenTo(448)};
  internal::Water sinking{RisenTo(-448)};

  internal::MoveOn(rising);
  internal::MoveOn(sinking);

  EXPECT_EQ(rising.heights[4u][4u], 448);
  EXPECT_EQ(sinking.heights[4u][4u], -448);
}

/*!
 * Test that a drop pushes the column it hits down by 416 parts and those at its
 * four sides by half of it; in a corner, by the two within the cube.
 */
TEST_F(WaterSurfaceTest, PushesTheWaterDown) {
  internal::Water middle{};
  internal::Water corner{};

  internal::Splash(middle, Voxel{3u, 2u, 0u});
  internal::Splash(corner, Voxel{7u, 0u, 0u});

  EXPECT_EQ(middle.heights[2u][3u], -416);
  EXPECT_EQ(middle.heights[2u][4u], -208);
  EXPECT_EQ(middle.heights[1u][3u], -208);
  EXPECT_EQ(middle.heights[1u][2u], 0);
  EXPECT_EQ(corner.heights[0u][7u], -416);
  EXPECT_EQ(corner.heights[0u][6u], -208);
  EXPECT_EQ(corner.heights[1u][7u], -208);
}

/*!
 * Test that the waves of a drop die away: 500 steps later no column is half a
 * voxel, 64 parts, from the level at rest.
 */
TEST_F(WaterSurfaceTest, LetsTheWavesDieAway) {
  internal::Water water{};
  internal::Splash(water, Voxel{2u, 5u, 0u});

  MoveOnBy(water, 500u);

  for (auto const& row : water.heights) {
    for (int16_t const height : row) {
      EXPECT_LT(height, 64);
      EXPECT_GT(height, -64);
    }
  }
}

/*!
 * Test that it starts as still water, layer 3 lit whole, with a drop in the top
 * layer at the first step.
 */
TEST_F(WaterSurfaceTest, StartsWithADropAboveStillWater) {
  WaterSurface effect;
  Frame still;
  Frame first;

  effect.Draw(still);
  effect.Step();
  effect.Draw(first);

  EXPECT_EQ(CountLit(still), 64u);
  EXPECT_EQ(CountLitInLayer(still, 3u), 64u);
  EXPECT_EQ(CountLit(first), 65u);
  EXPECT_EQ(CountLitInLayer(first, 7u), 1u);
}

/*!
 * Test that a drop falls, splashes and is followed by the next.
 *
 * - At the fifth step the drop has fallen the four layers to the water, whose
 *   voxel it shares.
 * - At the sixth it dents the water.
 * - 30 steps after the splash the next drop is at the top.
 */
TEST_F(WaterSurfaceTest, LetsADropFollowTheOther) {
  WaterSurface effect;
  Frame reached;
  Frame splashed;
  Frame before;
  Frame next;

  StepBy(effect, 5u);
  effect.Draw(reached);
  effect.Step();
  effect.Draw(splashed);
  StepBy(effect, 29u);
  effect.Draw(before);
  effect.Step();
  effect.Draw(next);

  EXPECT_EQ(CountLitInLayer(reached, 3u), 64u);
  EXPECT_LT(CountLitInLayer(splashed, 3u), 64u);
  EXPECT_EQ(CountLit(before), 64u);
  EXPECT_EQ(CountLit(next), 65u);
}

/*!
 * Test that in each of 1000 steps every column shows its surface, and a drop
 * beside at most, and that the waves reach the layers 1 to 6.
 */
TEST_F(WaterSurfaceTest, ShowsEachColumnInEachStep) {
  WaterSurface effect;
  uint8_t layers{0u};

  for (uint16_t step{0u}; step < 1000u; step++) {
    effect.Step();
    Frame frame;
    effect.Draw(frame);
    EXPECT_EQ(CountColumnsLighting(frame, 1u, 2u), 64u) << "step " << step;
    EXPECT_LE(CountLit(frame), 65u) << "step " << step;
    layers = utl::Bit<uint8_t>::Combine(layers, LitLayers(frame));
  }

  EXPECT_EQ(utl::Bit<uint8_t>::ReadBitGroup(layers, 0x7Eu), 0x7Eu);
}

/*!
 * Test that it is not done after 1000 steps: it runs on and on.
 */
TEST_F(WaterSurfaceTest, IsNeverDone) {
  WaterSurface effect;

  StepBy(effect, 1000u);

  EXPECT_FALSE(effect.IsDone());
}

/*!
 * Test that 50 steps in it draws the same on a frame with every voxel lit as on
 * a dark one.
 */
TEST_F(WaterSurfaceTest, DarkensWhatTheFrameHeld) {
  WaterSurface effect;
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
TEST_F(WaterSurfaceTest, StepsEach40Milliseconds) {
  WaterSurface const effect;

  EXPECT_EQ(effect.GetMillisecondsPerStep(), 40u);
}

/*!
 * Test that a step takes the time it is made with.
 */
TEST_F(WaterSurfaceTest, StepsEachTimeItIsMadeWith) {
  WaterSurface const effect{25u};

  EXPECT_EQ(effect.GetMillisecondsPerStep(), 25u);
}

}  // namespace
}  // namespace ledcube
