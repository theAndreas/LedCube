// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/effect/Snail.h"

#include <gtest/gtest.h>
#include <stdint.h>

#include "ledcube/Frame.h"
#include "ledcube/animation/Animation.h"
#include "test/support/fixtures/unit/ledcube/effect/SnailFixture.h"
#include "test/support/frames.h"
#include "test/support/stepping.h"

namespace ledcube {
namespace {

/*!
 * Test that Snail has the members a Player calls, of the types Animation.h
 * names, as the compiler checks.
 */
TEST_F(SnailTest, MeetsTheContractOfAnAnimation) {
  static_assert(internal::IsAnimation<Snail>::value,
                "Snail is an animation a Player can play");
}

/*!
 * Test that the ground passes below the snail toward x 0, by a voxel each 8
 * steps and 16 in all, seen by its dark gap in one voxel of 4; then it keeps
 * still.
 */
TEST_F(SnailTest, Creeps) {
  EXPECT_EQ(SeenAfter<Snail>(0u).GetVoxelsX(0u, 0u), 0xEEu);
  EXPECT_EQ(SeenAfter<Snail>(7u).GetVoxelsX(0u, 0u), 0xEEu);
  EXPECT_EQ(SeenAfter<Snail>(8u).GetVoxelsX(0u, 0u), 0x77u);
  EXPECT_EQ(SeenAfter<Snail>(16u).GetVoxelsX(0u, 0u), 0xBBu);
  EXPECT_EQ(SeenAfter<Snail>(127u).GetVoxelsX(0u, 0u), 0xDDu);
  EXPECT_EQ(SeenAfter<Snail>(128u).GetVoxelsX(0u, 0u), 0xEEu);
  EXPECT_EQ(SeenAfter<Snail>(255u).GetVoxelsX(0u, 0u), 0xEEu);
}

/*!
 * Test that it feels its way with one feeler and the other by turns: the one is
 * 2 voxels high above the head, up to layer 5, while the other is 1.
 */
TEST_F(SnailTest, FeelsItsWay) {
  EXPECT_EQ(SeenAfter<Snail>(0u).GetVoxelsZ(7u, 2u), 0x3Fu);
  EXPECT_EQ(SeenAfter<Snail>(0u).GetVoxelsZ(7u, 5u), 0x1Fu);
  EXPECT_EQ(SeenAfter<Snail>(8u).GetVoxelsZ(7u, 2u), 0x1Eu);
  EXPECT_EQ(SeenAfter<Snail>(8u).GetVoxelsZ(7u, 5u), 0x3Eu);
}

/*!
 * Test that the snail draws itself in, a part each 4 steps: its feelers, its
 * head and its foot, and at last its shell is lowered onto the ground.
 */
TEST_F(SnailTest, HidesInItsShell) {
  EXPECT_EQ(SeenAfter<Snail>(128u).GetVoxelsZ(7u, 2u), 0x3Fu);
  EXPECT_EQ(SeenAfter<Snail>(128u).GetVoxelsZ(7u, 5u), 0x3Fu);
  EXPECT_EQ(SeenAfter<Snail>(132u).GetVoxelsZ(7u, 2u), 0x1Fu);
  EXPECT_EQ(SeenAfter<Snail>(136u).GetVoxelsZ(7u, 2u), 0x0Fu);
  EXPECT_EQ(SeenAfter<Snail>(140u).GetVoxelsZ(7u, 2u), 0x03u);
  EXPECT_EQ(SeenAfter<Snail>(140u).GetVoxelsX(2u, 1u), 0xFFu);
  EXPECT_EQ(SeenAfter<Snail>(144u).GetVoxelsX(2u, 1u), 0x7Fu);
  EXPECT_EQ(SeenAfter<Snail>(148u).GetVoxelsX(2u, 1u), 0x3Fu);
  EXPECT_EQ(LitLayers(SeenAfter<Snail>(151u)), 0x7Fu);
  EXPECT_EQ(LitLayers(SeenAfter<Snail>(152u)), 0x3Fu);
  EXPECT_EQ(SeenAfter<Snail>(152u).GetVoxelsX(2u, 1u), 0x0Eu);
}

/*!
 * Test that it stays in its shell for 48 steps and comes out again, a part each
 * 8, in the order it went in turned round.
 */
TEST_F(SnailTest, ComesOutAgain) {
  EXPECT_EQ(CountDiffering(SeenAfter<Snail>(152u), SeenAfter<Snail>(199u)), 0u);
  EXPECT_EQ(CountDiffering(SeenAfter<Snail>(148u), SeenAfter<Snail>(200u)), 0u);
  EXPECT_EQ(CountDiffering(SeenAfter<Snail>(144u), SeenAfter<Snail>(208u)), 0u);
  EXPECT_EQ(CountDiffering(SeenAfter<Snail>(140u), SeenAfter<Snail>(216u)), 0u);
  EXPECT_EQ(CountDiffering(SeenAfter<Snail>(136u), SeenAfter<Snail>(224u)), 0u);
  EXPECT_EQ(CountDiffering(SeenAfter<Snail>(132u), SeenAfter<Snail>(232u)), 0u);
  EXPECT_EQ(CountDiffering(SeenAfter<Snail>(128u), SeenAfter<Snail>(240u)), 0u);
  EXPECT_EQ(CountDiffering(SeenAfter<Snail>(240u), SeenAfter<Snail>(255u)), 0u);
  EXPECT_EQ(CountDiffering(SeenAfter<Snail>(0u), SeenAfter<Snail>(256u)), 0u);
}

/*!
 * Test that the shell is a spiral, 4 voxels wide, seen from the side.
 */
TEST_F(SnailTest, CarriesASpiral) {
  Frame const hidden{SeenAfter<Snail>(152u)};

  for (uint8_t y{2u}; y < 6u; y++) {
    EXPECT_EQ(hidden.GetVoxelsX(y, 5u), 0x0Eu) << "y " << int{y};
    EXPECT_EQ(hidden.GetVoxelsX(y, 4u), 0x11u) << "y " << int{y};
    EXPECT_EQ(hidden.GetVoxelsX(y, 3u), 0x15u) << "y " << int{y};
    EXPECT_EQ(hidden.GetVoxelsX(y, 2u), 0x1Du) << "y " << int{y};
    EXPECT_EQ(hidden.GetVoxelsX(y, 1u), 0x0Eu) << "y " << int{y};
  }
}

/*!
 * Test that it is not done after 1000 steps: it runs on and on.
 */
TEST_F(SnailTest, IsNeverDone) {
  Snail effect;

  StepBy(effect, 1000u);

  EXPECT_FALSE(effect.IsDone());
}

/*!
 * Test that 20 steps in it draws the same on a frame with every voxel lit as on
 * a dark one.
 */
TEST_F(SnailTest, DarkensWhatTheFrameHeld) {
  Snail effect;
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
 * Test that a step takes 60 ms where it is made with no time of its own.
 */
TEST_F(SnailTest, StepsEach60Milliseconds) {
  Snail const effect;

  EXPECT_EQ(effect.GetMillisecondsPerStep(), 60u);
}

/*!
 * Test that a step takes the time it is made with.
 */
TEST_F(SnailTest, StepsEachTimeItIsMadeWith) {
  Snail const effect{25u};

  EXPECT_EQ(effect.GetMillisecondsPerStep(), 25u);
}

}  // namespace
}  // namespace ledcube
