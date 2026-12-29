// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/effect/Caterpillar.h"

#include <gtest/gtest.h>
#include <stdint.h>

#include "ledcube/Frame.h"
#include "ledcube/animation/Animation.h"
#include "test/support/fixtures/unit/ledcube/effect/CaterpillarFixture.h"
#include "test/support/frames.h"
#include "test/support/stepping.h"

namespace ledcube {
namespace {

/*!
 * Test that Caterpillar has the members a Player calls, of the types
 * Animation.h names, as the compiler checks.
 */
TEST_F(CaterpillarTest, MeetsTheContractOfAnAnimation) {
  static_assert(internal::IsAnimation<Caterpillar>::value,
                "Caterpillar is an animation a Player can play");
}

/*!
 * Test that the caterpillar creeps along the twig, in the layer above it, by a
 * voxel each 10 steps, and is 5 voxels long at first and 4 when its tail has
 * followed.
 */
TEST_F(CaterpillarTest, CreepsAlongTheTwig) {
  EXPECT_EQ(SeenAfter<Caterpillar>(0u).GetVoxelsX(4u, 5u), 0x01u);
  EXPECT_EQ(SeenAfter<Caterpillar>(9u).GetVoxelsX(4u, 5u), 0x01u);
  EXPECT_EQ(SeenAfter<Caterpillar>(10u).GetVoxelsX(4u, 5u), 0x03u);
  EXPECT_EQ(SeenAfter<Caterpillar>(44u).GetVoxelsX(4u, 5u), 0x1Fu);
  EXPECT_EQ(SeenAfter<Caterpillar>(45u).GetVoxelsX(4u, 5u), 0x1Eu);
  EXPECT_EQ(SeenAfter<Caterpillar>(45u).GetVoxelsX(4u, 4u), 0x0Fu);
}

/*!
 * Test that it goes down at the end of the twig, x 4, until it hangs there from
 * layer 4 to 1.
 */
TEST_F(CaterpillarTest, HangsItselfFromTheTwig) {
  EXPECT_EQ(SeenAfter<Caterpillar>(50u).GetVoxelsZ(4u, 4u), 0x30u);
  EXPECT_EQ(SeenAfter<Caterpillar>(79u).GetVoxelsZ(4u, 4u), 0x3Cu);
  EXPECT_EQ(SeenAfter<Caterpillar>(80u).GetVoxelsZ(4u, 4u), 0x1Eu);
  EXPECT_EQ(SeenAfter<Caterpillar>(80u).GetVoxelsX(4u, 5u), 0u);
}

/*!
 * Test that it spins the cocoon from the top, a layer each 8 steps, 3 x 3
 * voxels wide in the layers 1 to 3 and with a tip on the floor.
 */
TEST_F(CaterpillarTest, SpinsACocoon) {
  EXPECT_EQ(SeenAfter<Caterpillar>(95u).GetVoxelsZ(3u, 3u), 0x00u);
  EXPECT_EQ(SeenAfter<Caterpillar>(96u).GetVoxelsZ(3u, 3u), 0x08u);
  EXPECT_EQ(SeenAfter<Caterpillar>(104u).GetVoxelsZ(3u, 3u), 0x0Cu);
  EXPECT_EQ(SeenAfter<Caterpillar>(112u).GetVoxelsZ(5u, 5u), 0x0Eu);
  EXPECT_EQ(SeenAfter<Caterpillar>(119u).GetVoxelsZ(4u, 4u), 0x1Eu);
  EXPECT_EQ(SeenAfter<Caterpillar>(120u).GetVoxelsZ(4u, 4u), 0x1Fu);
}

/*!
 * Test that the cocoon hangs still for 32 steps, and that its lower end stirs
 * then, to the side and back each 4 steps.
 */
TEST_F(CaterpillarTest, StirsInTheCocoon) {
  EXPECT_EQ(CountDiffering(SeenAfter<Caterpillar>(120u),
                           SeenAfter<Caterpillar>(151u)),
            0u);
  EXPECT_EQ(SeenAfter<Caterpillar>(152u).GetVoxelsX(4u, 0u), 0x20u);
  EXPECT_EQ(SeenAfter<Caterpillar>(152u).GetVoxelsX(4u, 1u), 0x70u);
  EXPECT_EQ(SeenAfter<Caterpillar>(152u).GetVoxelsX(4u, 2u), 0x38u);
  EXPECT_EQ(SeenAfter<Caterpillar>(155u).GetVoxelsX(4u, 1u), 0x70u);
  EXPECT_EQ(SeenAfter<Caterpillar>(156u).GetVoxelsX(4u, 1u), 0x38u);
  EXPECT_EQ(SeenAfter<Caterpillar>(160u).GetVoxelsX(4u, 1u), 0x70u);
  EXPECT_EQ(SeenAfter<Caterpillar>(175u).GetVoxelsX(4u, 1u), 0x38u);
}

/*!
 * Test that the butterfly comes out of the cocoon and rests in its place, its
 * wings raised, half and spread by turns, a pose each 4 steps.
 */
TEST_F(CaterpillarTest, Hatches) {
  EXPECT_EQ(SeenAfter<Caterpillar>(176u).GetVoxelsX(4u, 1u), 0x10u);
  EXPECT_EQ(SeenAfter<Caterpillar>(176u).GetVoxelsX(4u, 3u), 0x28u);
  EXPECT_EQ(SeenAfter<Caterpillar>(179u).GetVoxelsX(4u, 3u), 0x28u);
  EXPECT_EQ(SeenAfter<Caterpillar>(180u).GetVoxelsX(4u, 3u), 0x44u);
  EXPECT_EQ(SeenAfter<Caterpillar>(184u).GetVoxelsX(4u, 1u), 0x7Cu);
  EXPECT_EQ(SeenAfter<Caterpillar>(184u).GetVoxelsX(4u, 3u), 0u);
}

/*!
 * Test that the butterfly flies out from below the twig, by a voxel each 4
 * steps toward y 0, and then up and out through the top of the cube, seen by
 * its body at x 4: it is in layer 7 at step 244 and gone at step 248.
 */
TEST_F(CaterpillarTest, FliesAway) {
  EXPECT_EQ(SeenAfter<Caterpillar>(211u).GetVoxelsY(4u, 1u), 0x18u);
  EXPECT_EQ(SeenAfter<Caterpillar>(212u).GetVoxelsY(4u, 1u), 0x0Cu);
  EXPECT_EQ(SeenAfter<Caterpillar>(220u).GetVoxelsY(4u, 1u), 0x03u);
  EXPECT_EQ(SeenAfter<Caterpillar>(224u).GetVoxelsY(4u, 2u), 0x03u);
  EXPECT_EQ(SeenAfter<Caterpillar>(236u).GetVoxelsY(4u, 5u), 0x03u);
  EXPECT_EQ(SeenAfter<Caterpillar>(240u).GetVoxelsY(4u, 6u), 0x03u);
  EXPECT_EQ(SeenAfter<Caterpillar>(244u).GetVoxelsY(4u, 7u), 0x03u);
  EXPECT_EQ(CountLit(SeenAfter<Caterpillar>(244u)), 6u);
  EXPECT_EQ(CountLit(SeenAfter<Caterpillar>(248u)), 4u);
}

/*!
 * Test that the next caterpillar comes after 256 steps.
 */
TEST_F(CaterpillarTest, StartsAnew) {
  EXPECT_EQ(
      CountDiffering(SeenAfter<Caterpillar>(0u), SeenAfter<Caterpillar>(256u)),
      0u);
}

/*!
 * Test that it is not done after 1000 steps: it runs on and on.
 */
TEST_F(CaterpillarTest, IsNeverDone) {
  Caterpillar effect;

  StepBy(effect, 1000u);

  EXPECT_FALSE(effect.IsDone());
}

/*!
 * Test that 100 steps in it draws the same on a frame with every voxel lit as
 * on a dark one.
 */
TEST_F(CaterpillarTest, DarkensWhatTheFrameHeld) {
  Caterpillar effect;
  StepBy(effect, 100u);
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
TEST_F(CaterpillarTest, StepsEach60Milliseconds) {
  Caterpillar const effect;

  EXPECT_EQ(effect.GetMillisecondsPerStep(), 60u);
}

/*!
 * Test that a step takes the time it is made with.
 */
TEST_F(CaterpillarTest, StepsEachTimeItIsMadeWith) {
  Caterpillar const effect{25u};

  EXPECT_EQ(effect.GetMillisecondsPerStep(), 25u);
}

}  // namespace
}  // namespace ledcube
