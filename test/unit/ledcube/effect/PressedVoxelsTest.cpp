// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/effect/PressedVoxels.h"

#include <gtest/gtest.h>

#include "ledcube/Frame.h"
#include "ledcube/animation/Animation.h"
#include "ledcube/effect/random.h"
#include "test/support/frames.h"
#include "test/support/stepping.h"

namespace ledcube {
namespace {

/*!
 * Test that PressedVoxels has the members a Player calls, of the types
 * Animation.h names, as the compiler checks.
 */
TEST(PressedVoxelsTest, MeetsTheContractOfAnAnimation) {
  static_assert(internal::IsAnimation<PressedVoxels>::kValue,
                "PressedVoxels is an animation a Player can play");
}

/*!
 * Test that it starts pressed flat, as the bottom layer.
 */
TEST(PressedVoxelsTest, StartsAsTheBottomLayer) {
  PressedVoxels const effect;
  Frame frame;

  effect.Draw(frame);

  EXPECT_EQ(LitLayers(frame), 0x01u);
  EXPECT_EQ(CountLit(frame), 64u);
}

/*!
 * Test that seeded with 1, drawn apart after 7 steps, each column lights one
 * voxel and each layer eight.
 */
TEST(PressedVoxelsTest, ScattersEightVoxelsOverEachLayer) {
  SeedEffects(1u);
  PressedVoxels effect;
  StepBy(effect, 7u);
  Frame frame;

  effect.Draw(frame);

  EXPECT_EQ(CountColumnsLighting(frame, 1u, 1u), 64u);
  EXPECT_EQ(CountLitInLayer(frame, 0u), 8u);
  EXPECT_EQ(CountLitInLayer(frame, 4u), 8u);
  EXPECT_EQ(CountLitInLayer(frame, 7u), 8u);
}

/*!
 * Test that at a bound of 3 the voxels above it lie in layer 3, 40 of them,
 * going up after 3 steps as coming down after 11, the same voxels.
 */
TEST(PressedVoxelsTest, PressesTheVoxelsBelowItsBound) {
  SeedEffects(1u);
  PressedVoxels effect;
  Frame up;
  Frame down;

  StepBy(effect, 3u);
  effect.Draw(up);
  StepBy(effect, 8u);
  effect.Draw(down);

  EXPECT_EQ(LitLayers(up), 0x0Fu);
  EXPECT_EQ(CountLitInLayer(up, 3u), 40u);
  EXPECT_EQ(CountDiffering(up, down), 0u);
}

/*!
 * Test that it is done after 14 steps and not a step before, and stays as it
 * is then.
 */
TEST(PressedVoxelsTest, IsDoneAfter14Steps) {
  PressedVoxels effect;
  StepBy(effect, 13u);
  bool const done_before{effect.IsDone()};
  Frame end;
  Frame later;

  effect.Step();
  bool const done{effect.IsDone()};
  effect.Draw(end);
  StepBy(effect, 3u);
  effect.Draw(later);

  EXPECT_FALSE(done_before);
  EXPECT_TRUE(done);
  EXPECT_TRUE(effect.IsDone());
  EXPECT_EQ(CountDiffering(end, later), 0u);
}

/*!
 * Test that 5 steps in it draws the same on a frame with every voxel lit as on
 * a dark one.
 */
TEST(PressedVoxelsTest, DarkensTheFrameFirst) {
  PressedVoxels effect;
  StepBy(effect, 5u);
  Frame dark;
  Frame lit;
  lit.SetVoxels();

  effect.Draw(dark);
  effect.Draw(lit);

  EXPECT_EQ(CountDiffering(dark, lit), 0u);
}

/*!
 * Test that a step takes 100 ms where it is made with no time of its own.
 */
TEST(PressedVoxelsTest, StepsEach100Milliseconds) {
  PressedVoxels const effect;

  EXPECT_EQ(effect.GetMillisecondsPerStep(), 100u);
}

/*!
 * Test that a step takes the time it is made with.
 */
TEST(PressedVoxelsTest, StepsEachTimeItIsMadeWith) {
  PressedVoxels const effect{25u};

  EXPECT_EQ(effect.GetMillisecondsPerStep(), 25u);
}

}  // namespace
}  // namespace ledcube
