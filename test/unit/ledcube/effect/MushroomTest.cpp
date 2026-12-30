// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/effect/Mushroom.h"

#include <gtest/gtest.h>
#include <stdint.h>

#include "ledcube/Frame.h"
#include "ledcube/animation/Animation.h"
#include "test/support/fixtures/unit/ledcube/effect/MushroomFixture.h"
#include "test/support/frames.h"
#include "test/support/stepping.h"

namespace ledcube {
namespace {

/*!
 * Test that Mushroom has the members a Player calls, of the types Animation.h
 * names, as the compiler checks.
 */
TEST_F(MushroomTest, MeetsTheContractOfAnAnimation) {
  static_assert(internal::IsAnimation<Mushroom>::value,
                "Mushroom is an animation a Player can play");
}

/*!
 * Test that the mushroom grows out of the ground within 64 steps, seen by the
 * height of its stalk and its cap at the middle, and its cap with it: 2 voxels
 * wide at first, and 4 from the middle of its way on.
 */
TEST_F(MushroomTest, Grows) {
  EXPECT_EQ(SeenAfter<Mushroom>(0u).GetVoxelsZ(3u, 3u), 0x01u);
  EXPECT_EQ(SeenAfter<Mushroom>(13u).GetVoxelsZ(3u, 3u), 0x03u);
  EXPECT_EQ(SeenAfter<Mushroom>(31u).GetVoxelsX(3u, 2u), 0x18u);
  EXPECT_EQ(SeenAfter<Mushroom>(39u).GetVoxelsX(3u, 3u), 0x3Cu);
  EXPECT_EQ(SeenAfter<Mushroom>(39u).GetVoxelsZ(3u, 3u), 0x1Fu);
  EXPECT_EQ(SeenAfter<Mushroom>(64u).GetVoxelsZ(3u, 3u), 0x7Fu);
  EXPECT_EQ(SeenAfter<Mushroom>(64u).GetVoxelsX(3u, 5u), 0x3Cu);
}

/*!
 * Test that the cap opens within 32 steps from 4 voxels to the 8 of the cube, a
 * dome of 3 layers, each narrower than the one below.
 */
TEST_F(MushroomTest, OpensTheCap) {
  EXPECT_EQ(SeenAfter<Mushroom>(74u).GetVoxelsX(3u, 5u), 0x3Cu);
  EXPECT_EQ(SeenAfter<Mushroom>(75u).GetVoxelsX(3u, 5u), 0x7Eu);
  EXPECT_EQ(SeenAfter<Mushroom>(95u).GetVoxelsX(3u, 5u), 0x7Eu);
  EXPECT_EQ(SeenAfter<Mushroom>(96u).GetVoxelsX(3u, 5u), 0xFFu);
  EXPECT_EQ(SeenAfter<Mushroom>(96u).GetVoxelsX(3u, 6u), 0x7Eu);
  EXPECT_EQ(SeenAfter<Mushroom>(96u).GetVoxelsX(3u, 7u), 0x3Cu);
}

/*!
 * Test that the first spore comes loose at step 96 in the layer below the cap,
 * and falls by a layer each 6 steps to the ground, where it lies for 40 steps
 * more: it is the one that is there alone, and the lowest later.
 */
TEST_F(MushroomTest, DropsASpore) {
  EXPECT_EQ(CountSpores(SeenAfter<Mushroom>(95u)), 0u);
  EXPECT_EQ(CountSpores(SeenAfter<Mushroom>(96u)), 1u);
  EXPECT_EQ(SeenAfter<Mushroom>(96u).GetVoxelsX(4u, 4u), 0x58u);
  EXPECT_EQ(LayersWithSpores(SeenAfter<Mushroom>(101u)), 0x10u);
  EXPECT_EQ(LayersWithSpores(SeenAfter<Mushroom>(102u)), 0x18u);
  EXPECT_EQ(LayersWithSpores(SeenAfter<Mushroom>(119u)), 0x1Eu);
  EXPECT_EQ(LayersWithSpores(SeenAfter<Mushroom>(120u)), 0x1Fu);
  EXPECT_EQ(CountSpores(SeenAfter<Mushroom>(159u)), 11u);
  EXPECT_EQ(CountSpores(SeenAfter<Mushroom>(160u)), 10u);
}

/*!
 * Test that a spore drifts round the stalk as it falls: the first one from x 6,
 * y 4 to x 3, y 6, more than a quarter of a turn.
 */
TEST_F(MushroomTest, LetsASporeDrift) {
  EXPECT_NE(SeenAfter<Mushroom>(96u).GetVoxel(6u, 4u, 4u), 0u);
  EXPECT_NE(SeenAfter<Mushroom>(120u).GetVoxel(3u, 6u, 0u), 0u);
  EXPECT_EQ(SeenAfter<Mushroom>(120u).GetVoxel(6u, 4u, 0u), 0u);
}

/*!
 * Test that the mushroom withers from step 208 on within 40, and is as small as
 * at first for 8 more, before it grows anew.
 */
TEST_F(MushroomTest, Withers) {
  EXPECT_EQ(SeenAfter<Mushroom>(212u).GetVoxelsZ(3u, 3u), 0xFFu);
  EXPECT_EQ(SeenAfter<Mushroom>(218u).GetVoxelsZ(3u, 3u), 0x7Fu);
  EXPECT_EQ(SeenAfter<Mushroom>(232u).GetVoxelsZ(3u, 3u), 0x0Fu);
  EXPECT_NE(CountLit(SeenAfter<Mushroom>(247u)), 4u);
  EXPECT_EQ(CountLit(SeenAfter<Mushroom>(248u)), 4u);
  EXPECT_EQ(
      CountDiffering(SeenAfter<Mushroom>(248u), SeenAfter<Mushroom>(256u)), 0u);
}

/*!
 * Test that it is not done after 1000 steps: it runs on and on.
 */
TEST_F(MushroomTest, IsNeverDone) {
  Mushroom effect;

  StepBy(effect, 1000u);

  EXPECT_FALSE(effect.IsDone());
}

/*!
 * Test that 90 steps in it draws the same on a frame with every voxel lit as on
 * a dark one.
 */
TEST_F(MushroomTest, DarkensWhatTheFrameHeld) {
  Mushroom effect;
  StepBy(effect, 90u);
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
TEST_F(MushroomTest, StepsEach50Milliseconds) {
  Mushroom const effect;

  EXPECT_EQ(effect.GetMillisecondsPerStep(), 50u);
}

/*!
 * Test that a step takes the time it is made with.
 */
TEST_F(MushroomTest, StepsEachTimeItIsMadeWith) {
  Mushroom const effect{25u};

  EXPECT_EQ(effect.GetMillisecondsPerStep(), 25u);
}

}  // namespace
}  // namespace ledcube
