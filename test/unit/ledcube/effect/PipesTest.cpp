// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/effect/Pipes.h"

#include <gtest/gtest.h>
#include <stdint.h>

#include "ledcube/Frame.h"
#include "ledcube/animation/Animation.h"
#include "ledcube/effect/random.h"
#include "ledcube/effect/way.h"
#include "test/support/fixtures/unit/ledcube/effect/PipesFixture.h"
#include "test/support/frames.h"
#include "test/support/stepping.h"

namespace ledcube {
namespace {

/*!
 * Test that Pipes has the members a Player calls, of the types Animation.h
 * names, as the compiler checks.
 */
TEST_F(PipesTest, MeetsTheContractOfAnAnimation) {
  static_assert(internal::IsAnimation<Pipes>::value,
                "Pipes is an animation a Player can play");
}

/*!
 * Test that a pipe can grow to a dark voxel beside its head alone: neither back
 * into itself, nor beyond the cube, nor beside another part of a pipe.
 */
TEST_F(PipesTest, GrowsWhereItTouchesNothingElse) {
  Frame pipes{PipeAlongX()};
  pipes.SetVoxel(4u, 5u, 3u);

  EXPECT_TRUE(internal::CanGrowTo(pipes, Voxel{5u, 3u, 3u}));
  EXPECT_FALSE(internal::CanGrowTo(pipes, Voxel{3u, 3u, 3u}));
  EXPECT_FALSE(internal::CanGrowTo(pipes, Voxel{2u, 3u, 3u}));
  EXPECT_FALSE(internal::CanGrowTo(pipes, Voxel{4u, 4u, 3u}));
  EXPECT_FALSE(internal::CanGrowTo(pipes, Voxel{8u, 3u, 3u}));
}

/*!
 * Test that a pipe goes straight on, up along x, way 0, at three steps in four
 * and takes a way of chance at the others: over 1000 draws it goes on most
 * often, turns as well, and never back.
 */
TEST_F(PipesTest, BendsNowAndThen) {
  Bends const bends{BendsOf1000()};

  EXPECT_GT(bends.straight, 700u);
  EXPECT_LT(bends.straight, 900u);
  EXPECT_EQ(bends.back, 0u);
}

/*!
 * Test that a pipe in a full cube has no way on, and another no place.
 */
TEST_F(PipesTest, FindsNeitherWayNorPlaceInAFullCube) {
  Frame full;
  full.SetVoxels();

  EXPECT_EQ(internal::WayOn(0u, full, Voxel{4u, 3u, 3u}), internal::kWays);
  EXPECT_FALSE(internal::IsInside(internal::PlaceForAPipe(full)));
}

/*!
 * Test that a place for a pipe is found where there is but one, though every
 * other voxel is lit or beside a lit one.
 */
TEST_F(PipesTest, FindsTheOnePlaceLeft) {
  Frame pipes;
  pipes.SetVoxels();
  pipes.SetVoxelsX(0u, 0u, 0xFCu);
  pipes.ClearVoxel(0u, 1u, 0u);
  pipes.ClearVoxel(0u, 0u, 1u);

  Voxel const place{internal::PlaceForAPipe(pipes)};

  EXPECT_EQ(place.x, 0u);
  EXPECT_EQ(place.y, 0u);
  EXPECT_EQ(place.z, 0u);
}

/*!
 * Test that the cube is dark at first, and that the first pipe grows a voxel a
 * step.
 */
TEST_F(PipesTest, GrowsAVoxelAStep) {
  Pipes effect;
  Frame before;
  before.SetVoxels();
  Frame first;
  Frame later;

  effect.Draw(before);
  effect.Step();
  effect.Draw(first);
  StepBy(effect, 4u);
  effect.Draw(later);

  EXPECT_EQ(CountLit(before), 0u);
  EXPECT_EQ(CountLit(first), 1u);
  EXPECT_EQ(CountLit(later), 5u);
}

/*!
 * Test that once it is done no voxel is left where a pipe could start, and
 * that no pipe touches another or itself, whatever the seed.
 */
TEST_P(PipesSeedTest, FillsTheCubeWithPipesThatDoNotTouch) {
  Pipes effect;
  Frame full;

  uint16_t const steps{StepUntilDone(effect)};
  effect.Draw(full);

  EXPECT_LT(steps, 2000u);
  EXPECT_EQ(CountRoom(full), 0u);
  EXPECT_EQ(CountTouching(full), 0u);
}

INSTANTIATE_TEST_SUITE_P(Seeds, PipesSeedTest, ::testing::Range(1u, 51u));

/*!
 * Test that the full cube rests for 20 steps before it is done, and stays as it
 * is with a step more.
 */
TEST_F(PipesTest, RestsBeforeItIsDone) {
  Pipes measured;
  uint16_t const steps{StepUntilDone(measured)};
  SeedEffects(1u);
  Pipes effect;
  Frame full;
  Frame later;

  StepBy(effect, static_cast<uint16_t>(steps - 20u));
  effect.Draw(full);
  StepBy(effect, 19u);
  bool const done_before{effect.IsDone()};
  StepBy(effect, 2u);
  effect.Draw(later);

  EXPECT_FALSE(done_before);
  EXPECT_TRUE(effect.IsDone());
  EXPECT_EQ(CountDiffering(full, later), 0u);
}

/*!
 * Test that 5 steps in it draws the same on a frame with every voxel lit as on
 * a dark one.
 */
TEST_F(PipesTest, DarkensWhatTheFrameHeld) {
  Pipes effect;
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
 * Test that a step takes 50 ms where it is made with no time of its own.
 */
TEST_F(PipesTest, StepsEach50Milliseconds) {
  Pipes const effect;

  EXPECT_EQ(effect.GetMillisecondsPerStep(), 50u);
}

/*!
 * Test that a step takes the time it is made with.
 */
TEST_F(PipesTest, StepsEachTimeItIsMadeWith) {
  Pipes const effect{25u};

  EXPECT_EQ(effect.GetMillisecondsPerStep(), 25u);
}

}  // namespace
}  // namespace ledcube
