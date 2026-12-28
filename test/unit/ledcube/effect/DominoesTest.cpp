// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/effect/Dominoes.h"

#include <gtest/gtest.h>
#include <stdint.h>

#include "ledcube/Frame.h"
#include "ledcube/animation/Animation.h"
#include "test/support/frames.h"
#include "test/support/stepping.h"

namespace ledcube {
namespace {

/*!
 * Test that Dominoes has the members a Player calls, of the types Animation.h
 * names, as the compiler checks.
 */
TEST(DominoesTest, MeetsTheContractOfAnAnimation) {
  static_assert(internal::IsAnimation<Dominoes>::value,
                "Dominoes is an animation a Player can play");
}

/*!
 * Test that an upright domino is a column of five voxels from the ground on.
 */
TEST(DominoesTest, DrawsAnUprightDomino) {
  Frame frame;

  internal::DrawDomino(frame, internal::Domino{0u, 0u});

  EXPECT_EQ(CountLit(frame), 5u);
  EXPECT_EQ(frame.GetVoxelsZ(0u, 7u), 0x1Fu);
}

/*!
 * Test that a domino that falls leans along the ring, its foot where it stood:
 * at a tilt of 2 its tip is three voxels on in layer 3.
 */
TEST(DominoesTest, TiltsADominoAboutItsFoot) {
  Frame frame;

  internal::DrawDomino(frame, internal::Domino{0u, 2u});

  EXPECT_EQ(frame.GetVoxel(0u, 7u, 0u), 1u);
  EXPECT_EQ(frame.GetVoxel(0u, 4u, 3u), 1u);
  EXPECT_EQ(CountLitInLayer(frame, 4u), 0u);
}

/*!
 * Test that a domino at the end of the ring falls past where the ring starts:
 * flat, it lies on the last two columns and the first three.
 */
TEST(DominoesTest, LaysADominoRoundTheStartOfTheRing) {
  Frame frame;

  internal::DrawDomino(frame, internal::Domino{26u, 4u});

  EXPECT_EQ(CountLitInLayer(frame, 0u), 5u);
  EXPECT_EQ(frame.GetVoxel(2u, 7u, 0u), 1u);
  EXPECT_EQ(frame.GetVoxel(1u, 7u, 0u), 1u);
  EXPECT_EQ(frame.GetVoxel(0u, 5u, 0u), 1u);
}

/*!
 * Test that it starts with fourteen dominoes upright, a dark column between
 * each two.
 */
TEST(DominoesTest, StartsWithEachDominoUpright) {
  Dominoes const effect;
  Frame frame;

  effect.Draw(frame);

  EXPECT_EQ(CountLit(frame), 70u);
  EXPECT_EQ(CountColumnsLighting(frame, 5u, 5u), 14u);
}

/*!
 * Test that the first domino has fallen after four steps, when the third still
 * stands, at x 0, y 3.
 */
TEST(DominoesTest, FallsOneDominoAfterTheOther) {
  Dominoes effect;
  Frame frame;

  StepBy(effect, 4u);
  effect.Draw(frame);

  EXPECT_EQ(frame.GetVoxelsZ(0u, 7u), 0x01u);
  EXPECT_EQ(frame.GetVoxelsZ(0u, 3u), 0x1Fu);
}

/*!
 * Test that all lie as a ring on the ground after 43 steps, not a step before,
 * and still after 15 more.
 */
TEST(DominoesTest, LaysThemAsARingOnTheGround) {
  Dominoes effect;
  Frame before;
  Frame lying;
  Frame rested;

  StepBy(effect, 42u);
  effect.Draw(before);
  effect.Step();
  effect.Draw(lying);
  StepBy(effect, 15u);
  effect.Draw(rested);

  EXPECT_NE(LitLayers(before), 0x01u);
  EXPECT_EQ(LitLayers(lying), 0x01u);
  EXPECT_EQ(CountLit(lying), 28u);
  EXPECT_EQ(CountDiffering(lying, rested), 0u);
}

/*!
 * Test that they rise in the reverse order: 10 steps after the rest they are as
 * 10 steps before they all lay.
 */
TEST(DominoesTest, RisesInTheReverseOrder) {
  Dominoes effect;
  Frame falling;
  Frame rising;

  StepBy(effect, 33u);
  effect.Draw(falling);
  StepBy(effect, 35u);
  effect.Draw(rising);

  EXPECT_NE(LitLayers(falling), 0x01u);
  EXPECT_EQ(CountDiffering(falling, rising), 0u);
}

/*!
 * Test that it is done after 110 steps, 4.4 s, not a step before, with each
 * domino upright, and stays so.
 */
TEST(DominoesTest, IsDoneOnceTheyStandAgain) {
  Dominoes effect;
  Frame start;
  Frame end;
  Frame later;
  effect.Draw(start);

  StepBy(effect, 109u);
  bool const done_before{effect.IsDone()};
  effect.Step();
  bool const done{effect.IsDone()};
  effect.Draw(end);
  StepBy(effect, 300u);
  effect.Draw(later);

  EXPECT_FALSE(done_before);
  EXPECT_TRUE(done);
  EXPECT_TRUE(effect.IsDone());
  EXPECT_EQ(CountDiffering(start, end), 0u);
  EXPECT_EQ(CountDiffering(start, later), 0u);
}

/*!
 * Test that 20 steps in it draws the same on a frame with every voxel lit as on
 * a dark one.
 */
TEST(DominoesTest, DarkensWhatTheFrameHeld) {
  Dominoes effect;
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
 * Test that a step takes 40 ms where it is made with no time of its own.
 */
TEST(DominoesTest, StepsEach40Milliseconds) {
  Dominoes const effect;

  EXPECT_EQ(effect.GetMillisecondsPerStep(), 40u);
}

/*!
 * Test that a step takes the time it is made with.
 */
TEST(DominoesTest, StepsEachTimeItIsMadeWith) {
  Dominoes const effect{25u};

  EXPECT_EQ(effect.GetMillisecondsPerStep(), 25u);
}

}  // namespace
}  // namespace ledcube
