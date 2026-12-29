// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/effect/Whale.h"

#include <gtest/gtest.h>
#include <stdint.h>

#include "ledcube/Frame.h"
#include "ledcube/animation/Animation.h"
#include "test/support/fixtures/unit/ledcube/effect/WhaleFixture.h"
#include "test/support/frames.h"
#include "test/support/stepping.h"

namespace ledcube {
namespace {

/*!
 * Test that Whale has the members a Player calls, of the types Animation.h
 * names, as the compiler checks.
 */
TEST_F(WhaleTest, MeetsTheContractOfAnAnimation) {
  static_assert(internal::IsAnimation<Whale>::value,
                "Whale is an animation a Player can play");
}

/*!
 * Test that it comes up through the water and lies at the surface: out of sight
 * for 32 steps, it is seen from step 36 on, and in the layers 3 and 4 from step
 * 72 to 136.
 */
TEST_F(WhaleTest, ComesUp) {
  EXPECT_EQ(LayersOfTheWhale(SeenAfter<Whale>(0u)), 0u);
  EXPECT_EQ(LayersOfTheWhale(SeenAfter<Whale>(35u)), 0u);
  EXPECT_EQ(LayersOfTheWhale(SeenAfter<Whale>(36u)), 0x01u);
  EXPECT_EQ(LayersOfTheWhale(SeenAfter<Whale>(52u)), 0x06u);
  EXPECT_EQ(LayersOfTheWhale(SeenAfter<Whale>(72u)), 0x18u);
  EXPECT_EQ(LayersOfTheWhale(SeenAfter<Whale>(136u)), 0x18u);
}

/*!
 * Test that it dives with its head down: it stands upright at step 184, its
 * head on the ground and its fluke, 6 voxels wide, out of the water in layer 6,
 * and sinks so, the fluke last, until it is gone at step 222.
 */
TEST_F(WhaleTest, DivesWithItsFlukeLast) {
  Frame const upright{SeenAfter<Whale>(184u)};
  Frame const last{SeenAfter<Whale>(217u)};

  EXPECT_EQ(LayersOfTheWhale(upright), 0x7Fu);
  EXPECT_EQ(upright.GetVoxelsY(3u, 6u), 0x7Eu);
  EXPECT_EQ(upright.GetVoxelsY(3u, 0u), 0x18u);
  EXPECT_EQ(LayersOfTheWhale(last), 0x01u);
  EXPECT_EQ(last.GetVoxelsY(3u, 0u), 0x7Eu);
  EXPECT_EQ(LayersOfTheWhale(SeenAfter<Whale>(222u)), 0u);
  EXPECT_EQ(LayersOfTheWhale(SeenAfter<Whale>(255u)), 0u);
}

/*!
 * Test that it is shaped as a whale: 7 voxels long, with a narrow head, a body
 * of 4 voxels, a narrow tail and a fluke of 6.
 */
TEST_F(WhaleTest, HasAFluke) {
  Frame const flat{SeenAfter<Whale>(72u)};

  EXPECT_EQ(flat.GetVoxelsY(0u, 3u), 0x7Eu);
  EXPECT_EQ(flat.GetVoxelsY(1u, 3u), 0x18u);
  EXPECT_EQ(flat.GetVoxelsY(4u, 3u), 0x3Cu);
  EXPECT_EQ(flat.GetVoxelsY(6u, 3u), 0x18u);
  EXPECT_EQ(flat.GetVoxelsX(3u, 3u), 0x7Fu);
  EXPECT_EQ(flat.GetVoxelsX(3u, 4u), 0x7Cu);
}

/*!
 * Test that it blows: from step 72 on its spout rises above its head by a voxel
 * each 4 steps, up to the top of the cube, where drops fall and rise about it
 * by turns; at step 136 it ends.
 */
TEST_F(WhaleTest, Blows) {
  EXPECT_EQ(SpoutOf(SeenAfter<Whale>(75u)), 0u);
  EXPECT_EQ(SpoutOf(SeenAfter<Whale>(76u)), 0x20u);
  EXPECT_EQ(SpoutOf(SeenAfter<Whale>(80u)), 0x60u);
  EXPECT_EQ(SpoutOf(SeenAfter<Whale>(84u)), 0xE0u);
  EXPECT_EQ(CountLitInLayer(SeenAfter<Whale>(84u), 7u), 1u);
  EXPECT_EQ(CountLitInLayer(SeenAfter<Whale>(88u), 7u), 5u);
  EXPECT_EQ(CountLitInLayer(SeenAfter<Whale>(88u), 6u), 1u);
  EXPECT_EQ(CountLitInLayer(SeenAfter<Whale>(92u), 7u), 1u);
  EXPECT_EQ(CountLitInLayer(SeenAfter<Whale>(92u), 6u), 5u);
  EXPECT_EQ(SpoutOf(SeenAfter<Whale>(135u)), 0xE0u);
  EXPECT_EQ(SpoutOf(SeenAfter<Whale>(136u)), 0u);
}

/*!
 * Test that the waves lie in layer 4 all the time, and drift by a voxel each 8
 * steps.
 */
TEST_F(WhaleTest, SwimsBetweenTheWaves) {
  EXPECT_EQ(SeenAfter<Whale>(0u).GetVoxelsX(0u, 4u), 0xEEu);
  EXPECT_EQ(SeenAfter<Whale>(7u).GetVoxelsX(0u, 4u), 0xEEu);
  EXPECT_EQ(SeenAfter<Whale>(8u).GetVoxelsX(7u, 4u), 0x77u);
  EXPECT_EQ(CountLit(SeenAfter<Whale>(8u)), 12u);
}

/*!
 * Test that it is not done after 1000 steps: it runs on and on.
 */
TEST_F(WhaleTest, IsNeverDone) {
  Whale effect;

  StepBy(effect, 1000u);

  EXPECT_FALSE(effect.IsDone());
}

/*!
 * Test that 90 steps in it draws the same on a frame with every voxel lit as on
 * a dark one.
 */
TEST_F(WhaleTest, DarkensWhatTheFrameHeld) {
  Whale effect;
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
TEST_F(WhaleTest, StepsEach50Milliseconds) {
  Whale const effect;

  EXPECT_EQ(effect.GetMillisecondsPerStep(), 50u);
}

/*!
 * Test that a step takes the time it is made with.
 */
TEST_F(WhaleTest, StepsEachTimeItIsMadeWith) {
  Whale const effect{25u};

  EXPECT_EQ(effect.GetMillisecondsPerStep(), 25u);
}

}  // namespace
}  // namespace ledcube
