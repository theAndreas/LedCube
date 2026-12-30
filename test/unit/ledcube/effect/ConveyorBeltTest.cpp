// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/effect/ConveyorBelt.h"

#include <gtest/gtest.h>
#include <stdint.h>

#include "ledcube/Frame.h"
#include "ledcube/animation/Animation.h"
#include "test/support/fixtures/unit/ledcube/effect/ConveyorBeltFixture.h"
#include "test/support/frames.h"
#include "test/support/stepping.h"

namespace ledcube {
namespace {

/*!
 * Test that ConveyorBelt has the members a Player calls, of the types
 * Animation.h names, as the compiler checks.
 */
TEST_F(ConveyorBeltTest, MeetsTheContractOfAnAnimation) {
  static_assert(internal::IsAnimation<ConveyorBelt>::value,
                "ConveyorBelt is an animation a Player can play");
}

/*!
 * Test that the belt runs on by a voxel each 5 steps, seen by its row at y 2,
 * where no box is: its dark seam goes from x 0 along the top toward x 5, while
 * the other one goes back along the bottom.
 */
TEST_F(ConveyorBeltTest, RunsTheBelt) {
  EXPECT_EQ(SeenAfter<ConveyorBelt>(0u).GetVoxelsX(2u, 3u), 0x3Eu);
  EXPECT_EQ(SeenAfter<ConveyorBelt>(4u).GetVoxelsX(2u, 3u), 0x3Eu);
  EXPECT_EQ(SeenAfter<ConveyorBelt>(5u).GetVoxelsX(2u, 3u), 0x3Du);
  EXPECT_EQ(SeenAfter<ConveyorBelt>(5u).GetVoxelsX(2u, 1u), 0x2Fu);
  EXPECT_EQ(SeenAfter<ConveyorBelt>(25u).GetVoxelsX(2u, 3u), 0x1Fu);
  EXPECT_EQ(SeenAfter<ConveyorBelt>(25u).GetVoxelsX(2u, 1u), 0x3Eu);
}

/*!
 * Test that the belt turns down at x 5 and up at x 0: after 30 steps its two
 * seams are at its ends, and at the start none is.
 */
TEST_F(ConveyorBeltTest, TurnsAtItsEnds) {
  EXPECT_EQ(SeenAfter<ConveyorBelt>(30u).GetVoxelsX(2u, 2u), 0x00u);
  EXPECT_EQ(SeenAfter<ConveyorBelt>(30u).GetVoxelsX(2u, 3u), 0x3Fu);
  EXPECT_EQ(SeenAfter<ConveyorBelt>(30u).GetVoxelsX(2u, 1u), 0x3Fu);
  EXPECT_EQ(SeenAfter<ConveyorBelt>(0u).GetVoxelsX(2u, 2u), 0x21u);
  EXPECT_EQ(SeenAfter<ConveyorBelt>(0u).GetVoxelsY(1u, 3u), 0x3Cu);
}

/*!
 * Test that a box falls onto the belt at x 0 within 6 steps, ever faster, seen
 * by its column at x 0, where the belt lies in the layers 1 to 3.
 */
TEST_F(ConveyorBeltTest, DropsABoxOnTheBelt) {
  EXPECT_EQ(SeenAfter<ConveyorBelt>(2u).GetVoxelsZ(0u, 3u), 0x06u);
  EXPECT_EQ(SeenAfter<ConveyorBelt>(3u).GetVoxelsZ(0u, 3u), 0x86u);
  EXPECT_EQ(SeenAfter<ConveyorBelt>(5u).GetVoxelsZ(0u, 3u), 0xCEu);
  EXPECT_EQ(SeenAfter<ConveyorBelt>(6u).GetVoxelsZ(0u, 3u), 0x3Eu);
}

/*!
 * Test that the box, 2 voxels wide each way, rides along with the belt from x 0
 * to 5: it is at x 0 up to step 9, at x 1 from step 10 and at x 5 from step 30
 * on, until it drops after step 34.
 */
TEST_F(ConveyorBeltTest, CarriesTheBox) {
  EXPECT_EQ(SeenAfter<ConveyorBelt>(9u).GetVoxelsX(3u, 4u), 0x03u);
  EXPECT_EQ(SeenAfter<ConveyorBelt>(10u).GetVoxelsX(3u, 4u), 0x06u);
  EXPECT_EQ(SeenAfter<ConveyorBelt>(29u).GetVoxelsX(3u, 4u), 0x30u);
  EXPECT_EQ(SeenAfter<ConveyorBelt>(30u).GetVoxelsX(3u, 4u), 0x60u);
  EXPECT_EQ(SeenAfter<ConveyorBelt>(34u).GetVoxelsX(3u, 4u), 0x60u);
  EXPECT_EQ(SeenAfter<ConveyorBelt>(34u).GetVoxelsX(4u, 5u), 0x60u);
  EXPECT_EQ(SeenAfter<ConveyorBelt>(34u).GetVoxelsY(5u, 4u), 0x18u);
}

/*!
 * Test that the box drops off the end at x 6 after 35 steps, as the next one
 * comes, and falls out of the cube within 8 more.
 */
TEST_F(ConveyorBeltTest, DropsTheBoxOffTheEnd) {
  EXPECT_EQ(SeenAfter<ConveyorBelt>(35u).GetVoxelsZ(6u, 3u), 0x30u);
  EXPECT_EQ(SeenAfter<ConveyorBelt>(38u).GetVoxelsZ(6u, 3u), 0x18u);
  EXPECT_EQ(SeenAfter<ConveyorBelt>(41u).GetVoxelsZ(6u, 3u), 0x03u);
  EXPECT_EQ(SeenAfter<ConveyorBelt>(42u).GetVoxelsZ(6u, 3u), 0x01u);
  EXPECT_EQ(SeenAfter<ConveyorBelt>(43u).GetVoxelsZ(6u, 3u), 0x00u);
}

/*!
 * Test that it looks as at its start after 35 steps, when the next box comes.
 */
TEST_F(ConveyorBeltTest, StartsAnewWithEachBox) {
  EXPECT_EQ(
      CountDiffering(SeenAfter<ConveyorBelt>(0u), SeenAfter<ConveyorBelt>(35u)),
      0u);
  EXPECT_NE(
      CountDiffering(SeenAfter<ConveyorBelt>(0u), SeenAfter<ConveyorBelt>(34u)),
      0u);
}

/*!
 * Test that it is not done after 1000 steps: it runs on and on.
 */
TEST_F(ConveyorBeltTest, IsNeverDone) {
  ConveyorBelt effect;

  StepBy(effect, 1000u);

  EXPECT_FALSE(effect.IsDone());
}

/*!
 * Test that 20 steps in it draws the same on a frame with every voxel lit as on
 * a dark one.
 */
TEST_F(ConveyorBeltTest, DarkensWhatTheFrameHeld) {
  ConveyorBelt effect;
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
 * Test that a step takes 50 ms where it is made with no time of its own.
 */
TEST_F(ConveyorBeltTest, StepsEach50Milliseconds) {
  ConveyorBelt const effect;

  EXPECT_EQ(effect.GetMillisecondsPerStep(), 50u);
}

/*!
 * Test that a step takes the time it is made with.
 */
TEST_F(ConveyorBeltTest, StepsEachTimeItIsMadeWith) {
  ConveyorBelt const effect{25u};

  EXPECT_EQ(effect.GetMillisecondsPerStep(), 25u);
}

}  // namespace
}  // namespace ledcube
