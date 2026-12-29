// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/effect/Popcorn.h"

#include <gtest/gtest.h>
#include <stdint.h>

#include "ledcube/Frame.h"
#include "ledcube/animation/Animation.h"
#include "test/support/fixtures/unit/ledcube/effect/PopcornFixture.h"
#include "test/support/frames.h"
#include "test/support/stepping.h"

namespace ledcube {
namespace {

/*!
 * Test that Popcorn has the members a Player calls, of the types Animation.h
 * names, as the compiler checks.
 */
TEST_F(PopcornTest, MeetsTheContractOfAnAnimation) {
  static_assert(internal::IsAnimation<Popcorn>::value,
                "Popcorn is an animation a Player can play");
}

/*!
 * Test that the heap grows until the pan is full: 16 grains lie in the lowest
 * layer once the 16th has landed, and 48 in three layers from step 205 on.
 */
TEST_F(PopcornTest, FillsThePan) {
  EXPECT_EQ(GrainsInLayer(SeenAfter<Popcorn>(0u), 1u), 0u);
  EXPECT_EQ(GrainsInLayer(SeenAfter<Popcorn>(80u), 1u), 16u);
  EXPECT_EQ(GrainsInLayer(SeenAfter<Popcorn>(150u), 2u), 16u);
  EXPECT_LT(GrainsInLayer(SeenAfter<Popcorn>(200u), 3u), 16u);
  EXPECT_EQ(GrainsInLayer(SeenAfter<Popcorn>(205u), 3u), 16u);
}

/*!
 * Test that the first grain flies in an arc: it pops in the middle of the pan,
 * is in layer 5 after 8 steps, 4 above it, and lands at x 1, y 2 after 16.
 */
TEST_F(PopcornTest, LetsAGrainFly) {
  EXPECT_EQ(CountLit(SeenAfter<Popcorn>(0u)),
            CountLit(SeenAfter<Popcorn>(1u)) - 1u);
  EXPECT_NE(SeenAfter<Popcorn>(2u).GetVoxel(3u, 3u, 2u), 0u);
  EXPECT_NE(SeenAfter<Popcorn>(8u).GetVoxel(2u, 3u, 5u), 0u);
  EXPECT_EQ(CountLitInLayer(SeenAfter<Popcorn>(8u), 5u), 1u);
  EXPECT_NE(SeenAfter<Popcorn>(12u).GetVoxel(2u, 2u, 4u), 0u);
  EXPECT_EQ(SeenAfter<Popcorn>(14u).GetVoxel(1u, 2u, 1u), 0u);
  EXPECT_NE(SeenAfter<Popcorn>(16u).GetVoxel(1u, 2u, 1u), 0u);
}

/*!
 * Test that the heap does not grow row by row: the second and the third grain
 * land aslant from the one before, at x 2, y 3 and at x 3, y 4.
 */
TEST_F(PopcornTest, SpreadsTheHeap) {
  Frame const heap{SeenAfter<Popcorn>(28u)};

  EXPECT_EQ(heap.GetVoxelsX(2u, 1u), 0x23u);
  EXPECT_EQ(heap.GetVoxelsX(3u, 1u), 0xE5u);
  EXPECT_EQ(heap.GetVoxelsX(4u, 1u), 0x29u);
}

/*!
 * Test that the grains pop not quite evenly: the first four at the steps 0, 7,
 * 10 and 13, each seen above its place in the pan 2 steps later.
 */
TEST_F(PopcornTest, PopsUnevenly) { EXPECT_EQ(StepsThatPop(), "0 7 10 13"); }

/*!
 * Test that the heap stays whole until step 240 and is eaten from the top, a
 * layer each 8 steps, until the pan is empty again after 256.
 */
TEST_F(PopcornTest, IsEaten) {
  EXPECT_EQ(LitLayers(SeenAfter<Popcorn>(239u)), 0x0Fu);
  EXPECT_EQ(LitLayers(SeenAfter<Popcorn>(240u)), 0x07u);
  EXPECT_EQ(LitLayers(SeenAfter<Popcorn>(248u)), 0x03u);
  EXPECT_EQ(GrainsInLayer(SeenAfter<Popcorn>(248u), 1u), 16u);
  EXPECT_EQ(CountDiffering(SeenAfter<Popcorn>(256u), SeenAfter<Popcorn>(0u)),
            0u);
}

/*!
 * Test that the pan of 6 x 6 voxels stands on the floor, its edge and its
 * handle a layer above.
 */
TEST_F(PopcornTest, HasAHandle) {
  Frame const empty{SeenAfter<Popcorn>(0u)};

  EXPECT_EQ(CountLitInLayer(empty, 0u), 36u);
  EXPECT_EQ(CountLitInLayer(empty, 1u), 22u);
  EXPECT_EQ(empty.GetVoxelsX(1u, 1u), 0x3Fu);
  EXPECT_EQ(empty.GetVoxelsX(2u, 1u), 0x21u);
  EXPECT_EQ(empty.GetVoxelsX(3u, 1u), 0xE1u);
}

/*!
 * Test that it is not done after 1000 steps: it runs on and on.
 */
TEST_F(PopcornTest, IsNeverDone) {
  Popcorn effect;

  StepBy(effect, 1000u);

  EXPECT_FALSE(effect.IsDone());
}

/*!
 * Test that 60 steps in it draws the same on a frame with every voxel lit as on
 * a dark one.
 */
TEST_F(PopcornTest, DarkensWhatTheFrameHeld) {
  Popcorn effect;
  StepBy(effect, 60u);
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
TEST_F(PopcornTest, StepsEach50Milliseconds) {
  Popcorn const effect;

  EXPECT_EQ(effect.GetMillisecondsPerStep(), 50u);
}

/*!
 * Test that a step takes the time it is made with.
 */
TEST_F(PopcornTest, StepsEachTimeItIsMadeWith) {
  Popcorn const effect{25u};

  EXPECT_EQ(effect.GetMillisecondsPerStep(), 25u);
}

}  // namespace
}  // namespace ledcube
