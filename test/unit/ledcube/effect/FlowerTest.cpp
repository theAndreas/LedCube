// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/effect/Flower.h"

#include <gtest/gtest.h>
#include <stdint.h>

#include "ledcube/Frame.h"
#include "ledcube/animation/Animation.h"
#include "test/support/frames.h"
#include "test/support/stepping.h"

namespace ledcube {
namespace {

/*!
 * Test that Flower has the members a Player calls, of the types Animation.h
 * names, as the compiler checks.
 */
TEST(FlowerTest, MeetsTheContractOfAnAnimation) {
  static_assert(internal::IsAnimation<Flower>::value,
                "Flower is an animation a Player can play");
}

/*!
 * Test that the stem comes out of the ground, two voxels in the bottom layer,
 * and grows a layer each 8 steps to five.
 */
TEST(FlowerTest, GrowsAStem) {
  Flower effect;
  Frame first;
  Frame second;
  Frame grown;

  effect.Draw(first);
  StepBy(effect, 8u);
  effect.Draw(second);
  StepBy(effect, 31u);
  effect.Draw(grown);

  EXPECT_EQ(CountLit(first), 2u);
  EXPECT_EQ(LitLayers(first), 0x01u);
  EXPECT_EQ(LitLayers(second), 0x03u);
  EXPECT_EQ(LitLayers(grown), 0x1Fu);
  EXPECT_EQ(CountLit(grown), 10u);
}

/*!
 * Test that the bud stands closed on the stem: four voxels a layer in the
 * middle, up to the top layer once it is grown.
 */
TEST(FlowerTest, GrowsAClosedBud) {
  Flower effect;
  Frame young;
  Frame grown;

  StepBy(effect, 40u);
  effect.Draw(young);
  StepBy(effect, 20u);
  effect.Draw(grown);

  EXPECT_EQ(LitLayers(young), 0x3Fu);
  EXPECT_EQ(LitLayers(grown), 0xFFu);
  EXPECT_EQ(CountLitInLayer(grown, 7u), 4u);
  EXPECT_EQ(grown.GetVoxelsX(3u, 7u), 0x18u);
  EXPECT_EQ(grown.GetVoxelsX(4u, 7u), 0x18u);
}

/*!
 * Test that the blossom opens: half way its petals lean out, and after 96
 * steps they lie flat in the layer of its middle, as wide as the cube.
 */
TEST(FlowerTest, OpensItsPetals) {
  Flower effect;
  Frame half;
  Frame open;

  StepBy(effect, 80u);
  effect.Draw(half);
  StepBy(effect, 16u);
  effect.Draw(open);

  EXPECT_EQ(LitLayers(half), 0x7Fu);
  EXPECT_EQ(half.GetVoxelsX(3u, 6u), 0x42u);
  EXPECT_EQ(LitLayers(open), 0x1Fu);
  EXPECT_EQ(CountLitInLayer(open, 4u), 26u);
  EXPECT_EQ(open.GetVoxelsX(7u, 4u), 0x24u);
  EXPECT_EQ(open.GetVoxelsX(2u, 4u), 0x99u);
}

/*!
 * Test that it sheds its petals one after another: ten steps after the first
 * has come off, one is three layers down and another a layer, and at last each
 * lies on the ground, the stem alone above them.
 */
TEST(FlowerTest, ShedsItsPetals) {
  Flower effect;
  Frame blooming;
  Frame shedding;
  Frame bare;

  StepBy(effect, 120u);
  effect.Draw(blooming);
  StepBy(effect, 10u);
  effect.Draw(shedding);
  StepBy(effect, 62u);
  effect.Draw(bare);

  EXPECT_EQ(CountLitInLayer(blooming, 4u), 26u);
  EXPECT_LT(CountLitInLayer(shedding, 4u), 26u);
  EXPECT_GT(CountLitInLayer(shedding, 3u), 2u);
  EXPECT_GT(CountLitInLayer(shedding, 1u), 2u);
  EXPECT_EQ(CountLitInLayer(bare, 0u), 26u);
  EXPECT_EQ(CountLitInLayer(bare, 1u), 2u);
  EXPECT_EQ(CountLitInLayer(bare, 4u), 2u);
}

/*!
 * Test that it is done after 216 steps, and stays as it is with a step more.
 */
TEST(FlowerTest, IsDoneAfter216Steps) {
  Flower effect;
  Frame last;
  Frame later;

  StepBy(effect, 215u);
  bool const done_before{effect.IsDone()};
  StepBy(effect, 1u);
  bool const done{effect.IsDone()};
  effect.Draw(last);
  StepBy(effect, 1u);
  effect.Draw(later);

  EXPECT_FALSE(done_before);
  EXPECT_TRUE(done);
  EXPECT_TRUE(effect.IsDone());
  EXPECT_EQ(CountDiffering(last, later), 0u);
}

/*!
 * Test that 5 steps in it draws the same on a frame with every voxel lit as on
 * a dark one.
 */
TEST(FlowerTest, DarkensWhatTheFrameHeld) {
  Flower effect;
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
TEST(FlowerTest, StepsEach50Milliseconds) {
  Flower const effect;

  EXPECT_EQ(effect.GetMillisecondsPerStep(), 50u);
}

/*!
 * Test that a step takes the time it is made with.
 */
TEST(FlowerTest, StepsEachTimeItIsMadeWith) {
  Flower const effect{25u};

  EXPECT_EQ(effect.GetMillisecondsPerStep(), 25u);
}

}  // namespace
}  // namespace ledcube
