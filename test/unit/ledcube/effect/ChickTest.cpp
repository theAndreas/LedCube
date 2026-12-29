// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/effect/Chick.h"

#include <gtest/gtest.h>
#include <stdint.h>

#include "ledcube/Frame.h"
#include "ledcube/animation/Animation.h"
#include "test/support/fixtures/unit/ledcube/effect/ChickFixture.h"
#include "test/support/frames.h"
#include "test/support/stepping.h"

namespace ledcube {
namespace {

/*!
 * Test that Chick has the members a Player calls, of the types Animation.h
 * names, as the compiler checks.
 */
TEST_F(ChickTest, MeetsTheContractOfAnAnimation) {
  static_assert(internal::IsAnimation<Chick>::value,
                "Chick is an animation a Player can play");
}

/*!
 * Test that the egg lies still for 24 steps, and that its upper half, from
 * layer 4 on, then leans to the one side and the other by a voxel, four times
 * within 64 steps, and stands upright again.
 */
TEST_F(ChickTest, WobblesTheEgg) {
  Frame const still{SeenAfter<Chick>(0u)};

  EXPECT_EQ(CountDiffering(still, SeenAfter<Chick>(24u)), 0u);
  EXPECT_EQ(still.GetVoxelsX(3u, 7u), 0x18u);
  for (uint8_t swing{0u}; swing < 4u; swing++) {
    auto const start{static_cast<uint16_t>(24u + (swing * 16u))};
    Frame const one_side{SeenAfter<Chick>(static_cast<uint16_t>(start + 4u))};
    Frame const other_side{
        SeenAfter<Chick>(static_cast<uint16_t>(start + 12u))};
    EXPECT_EQ(one_side.GetVoxelsX(3u, 7u), 0x30u) << "swing " << int{swing};
    EXPECT_EQ(one_side.GetVoxelsX(3u, 4u), 0x84u) << "swing " << int{swing};
    EXPECT_EQ(one_side.GetVoxelsX(3u, 3u), 0x81u) << "swing " << int{swing};
    EXPECT_EQ(other_side.GetVoxelsX(3u, 7u), 0x0Cu) << "swing " << int{swing};
  }
  EXPECT_EQ(CountDiffering(still, SeenAfter<Chick>(88u)), 0u);
}

/*!
 * Test that the crack goes round the egg from x 0 to 7 within 32 steps, a
 * zigzag: dark in layer 3 at an even x, and in layer 4 at an odd one.
 */
TEST_F(ChickTest, CracksTheEgg) {
  EXPECT_EQ(SeenAfter<Chick>(91u).GetVoxelsX(3u, 3u), 0x81u);
  EXPECT_EQ(SeenAfter<Chick>(92u).GetVoxelsX(3u, 3u), 0x80u);
  EXPECT_EQ(SeenAfter<Chick>(96u).GetVoxelsX(3u, 4u), 0x40u);
  EXPECT_EQ(SeenAfter<Chick>(104u).GetVoxelsX(0u, 3u), 0x38u);
  EXPECT_EQ(SeenAfter<Chick>(120u).GetVoxelsX(0u, 3u), 0x28u);
  EXPECT_EQ(SeenAfter<Chick>(120u).GetVoxelsX(1u, 4u), 0x14u);
}

/*!
 * Test that the lid rises by a layer each 8 steps until it is off, and that the
 * chick below it reaches out as far: seen by the lid's crown and by the back of
 * the chick's head at x 4.
 */
TEST_F(ChickTest, LiftsTheLid) {
  EXPECT_EQ(SeenAfter<Chick>(127u).GetVoxelsZ(4u, 3u), 0x80u);
  EXPECT_EQ(SeenAfter<Chick>(127u).GetVoxelsX(3u, 4u), 0x40u);
  EXPECT_EQ(SeenAfter<Chick>(128u).GetVoxelsX(1u, 5u), 0x14u);
  EXPECT_EQ(SeenAfter<Chick>(128u).GetVoxelsZ(4u, 3u), 0x1Eu);
  EXPECT_EQ(SeenAfter<Chick>(136u).GetVoxelsX(1u, 6u), 0x14u);
  EXPECT_EQ(SeenAfter<Chick>(136u).GetVoxelsZ(4u, 3u), 0x3Eu);
  EXPECT_EQ(SeenAfter<Chick>(144u).GetVoxelsX(1u, 7u), 0x14u);
  EXPECT_EQ(SeenAfter<Chick>(144u).GetVoxelsZ(4u, 3u), 0x7Eu);
  EXPECT_EQ(CountLitInLayer(SeenAfter<Chick>(152u), 7u), 0u);
}

/*!
 * Test that the rest of the shell falls away from the top, a layer each 6
 * steps, once the lid is off: seen by its side at y 0, and in the lowest layer
 * by its ring of 12 voxels besides the 2 legs.
 */
TEST_F(ChickTest, DropsTheShell) {
  EXPECT_EQ(SeenAfter<Chick>(157u).GetVoxelsZ(3u, 0u), 0x0Eu);
  EXPECT_EQ(SeenAfter<Chick>(158u).GetVoxelsZ(3u, 0u), 0x06u);
  EXPECT_EQ(SeenAfter<Chick>(164u).GetVoxelsZ(3u, 0u), 0x02u);
  EXPECT_EQ(SeenAfter<Chick>(170u).GetVoxelsZ(3u, 0u), 0u);
  EXPECT_EQ(CountLitInLayer(SeenAfter<Chick>(175u), 0u), 14u);
  EXPECT_EQ(CountLitInLayer(SeenAfter<Chick>(176u), 0u), 2u);
}

/*!
 * Test that the chick looks toward x 7: its head from x 4 to 6 with eyes that
 * are dark right through it, its beak at x 7 and its tail at x 0.
 */
TEST_F(ChickTest, ShowsTheChick) {
  Frame const chick{SeenAfter<Chick>(176u)};

  EXPECT_EQ(chick.GetVoxelsX(3u, 6u), 0x70u);
  EXPECT_EQ(chick.GetVoxelsX(3u, 5u), 0x50u);
  EXPECT_EQ(chick.GetVoxelsX(3u, 4u), 0xF0u);
  EXPECT_EQ(chick.GetVoxelsX(3u, 3u), 0x1Fu);
  EXPECT_EQ(chick.GetVoxelsY(5u, 5u), 0u);
  EXPECT_EQ(chick.GetVoxelsY(6u, 5u), 0x3Cu);
}

/*!
 * Test that the chick hops 5 times by a layer, 8 steps on the floor and 8 in
 * the air, and flaps its wings: they are in layer 1 on the floor and in layer 3
 * in the air, 2 layers higher.
 */
TEST_F(ChickTest, Hops) {
  for (uint8_t hop{0u}; hop < 5u; hop++) {
    auto const start{static_cast<uint16_t>(176u + (hop * 16u))};
    for (uint8_t const step : {uint8_t{0u}, uint8_t{7u}}) {
      Frame const stands{SeenAfter<Chick>(static_cast<uint16_t>(start + step))};
      EXPECT_EQ(CountLitInLayer(stands, 0u), 2u) << "hop " << int{hop};
      EXPECT_EQ(stands.GetVoxelsZ(2u, 1u), 0x02u) << "hop " << int{hop};
    }
    for (uint8_t const step : {uint8_t{8u}, uint8_t{15u}}) {
      Frame const flies{SeenAfter<Chick>(static_cast<uint16_t>(start + step))};
      EXPECT_EQ(CountLitInLayer(flies, 0u), 0u) << "hop " << int{hop};
      EXPECT_EQ(flies.GetVoxelsZ(2u, 1u), 0x08u) << "hop " << int{hop};
      EXPECT_EQ(flies.GetVoxelsZ(2u, 6u), 0x08u) << "hop " << int{hop};
      EXPECT_EQ(flies.GetVoxelsX(3u, 6u), 0x50u) << "hop " << int{hop};
    }
  }
}

/*!
 * Test that there is a new egg after 256 steps.
 */
TEST_F(ChickTest, StartsWithANewEgg) {
  EXPECT_EQ(CountDiffering(SeenAfter<Chick>(0u), SeenAfter<Chick>(256u)), 0u);
  EXPECT_EQ(CountLitInLayer(SeenAfter<Chick>(255u), 0u), 0u);
}

/*!
 * Test that it is not done after 1000 steps: it runs on and on.
 */
TEST_F(ChickTest, IsNeverDone) {
  Chick effect;

  StepBy(effect, 1000u);

  EXPECT_FALSE(effect.IsDone());
}

/*!
 * Test that 40 steps in it draws the same on a frame with every voxel lit as on
 * a dark one.
 */
TEST_F(ChickTest, DarkensWhatTheFrameHeld) {
  Chick effect;
  StepBy(effect, 40u);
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
TEST_F(ChickTest, StepsEach50Milliseconds) {
  Chick const effect;

  EXPECT_EQ(effect.GetMillisecondsPerStep(), 50u);
}

/*!
 * Test that a step takes the time it is made with.
 */
TEST_F(ChickTest, StepsEachTimeItIsMadeWith) {
  Chick const effect{25u};

  EXPECT_EQ(effect.GetMillisecondsPerStep(), 25u);
}

}  // namespace
}  // namespace ledcube
