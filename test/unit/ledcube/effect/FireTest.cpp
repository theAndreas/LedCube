// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/effect/Fire.h"

#include <gtest/gtest.h>
#include <stdint.h>

#include <vector>

#include "ledcube/Frame.h"
#include "ledcube/animation/Animation.h"
#include "test/support/fixtures/unit/ledcube/effect/FireFixture.h"

namespace ledcube {
namespace {

/*!
 * Test that Fire has the members a Player calls, of the types
 * Animation.h names, as the compiler checks.
 */
TEST_F(FireTest, MeetsTheContractOfAnAnimation) {
  static_assert(internal::IsAnimation<Fire>::kValue,
                "Fire is an animation a Player can play");
}

/*!
 * Test that a frame lit in full is dark before the first step, which lights
 * the embers.
 */
TEST_F(FireTest, ShowsNothingAtFirst) {
  Fire const fire;
  Frame frame;
  frame.SetVoxels();

  fire.Draw(frame);

  EXPECT_EQ(frame.GetVoxelsXFast(0, 0), 0x00u);
  EXPECT_EQ(frame.GetVoxelsZFast(6, 5), 0x00u);
}

/*!
 * Test that at the first step of seed 1 the bottom layer shows embers of
 * chance, about half of its voxels.
 */
TEST_F(FireTest, LightsTheEmbersByChance) {
  Fire fire;
  StepBy(fire, 1u);
  Frame frame;

  fire.Draw(frame);

  EXPECT_EQ(frame.GetVoxelsXFast(0, 0), 0x19u);
  EXPECT_EQ(frame.GetVoxelsXFast(1, 0), 0x3Eu);
  EXPECT_EQ(frame.GetVoxelsXFast(2, 0), 0x3Au);
  EXPECT_EQ(frame.GetVoxelsXFast(3, 0), 0xB5u);
  EXPECT_EQ(frame.GetVoxelsXFast(4, 0), 0x1Fu);
  EXPECT_EQ(frame.GetVoxelsXFast(5, 0), 0x37u);
  EXPECT_EQ(frame.GetVoxelsXFast(6, 0), 0xD0u);
  EXPECT_EQ(frame.GetVoxelsXFast(7, 0), 0xBFu);
}

/*!
 * Test that at the second step of seed 1 the embers flicker: each row of the
 * bottom layer is lit anew by chance.
 */
TEST_F(FireTest, LetsTheEmbersFlicker) {
  Fire fire;
  StepBy(fire, 2u);
  Frame frame;

  fire.Draw(frame);

  EXPECT_EQ(frame.GetVoxelsXFast(0, 0), 0x7Du);
  EXPECT_EQ(frame.GetVoxelsXFast(1, 0), 0x3Fu);
  EXPECT_EQ(frame.GetVoxelsXFast(2, 0), 0xBFu);
  EXPECT_EQ(frame.GetVoxelsXFast(3, 0), 0xDEu);
  EXPECT_EQ(frame.GetVoxelsXFast(4, 0), 0xD8u);
  EXPECT_EQ(frame.GetVoxelsXFast(5, 0), 0xA2u);
  EXPECT_EQ(frame.GetVoxelsXFast(6, 0), 0x1Cu);
  EXPECT_EQ(frame.GetVoxelsXFast(7, 0), 0x49u);
}

/*!
 * Test that at the first step of seed 1 two of the six sparks come in, at
 * layer 1 right above the embers, and nothing else is lit above them.
 */
TEST_F(FireTest, LetsSparksComeInAboveTheEmbers) {
  Fire fire;
  StepBy(fire, 1u);
  Frame frame;

  fire.Draw(frame);

  EXPECT_EQ(SparksAt(frame, 6u, 4u), 0x02u);
  EXPECT_EQ(SparksAt(frame, 0u, 7u), 0x02u);
  EXPECT_EQ(frame.GetVoxelsXFast(0, 1), 0x00u);
  EXPECT_EQ(frame.GetVoxelsXFast(4, 1), 0x40u);
  EXPECT_EQ(frame.GetVoxelsXFast(7, 1), 0x01u);
}

/*!
 * Test that at the second step of seed 1 the two sparks have risen a layer.
 */
TEST_F(FireTest, LetsASparkRiseALayerAStep) {
  Fire fire;
  StepBy(fire, 2u);
  Frame frame;

  fire.Draw(frame);

  EXPECT_EQ(SparksAt(frame, 6u, 4u), 0x04u);
  EXPECT_EQ(SparksAt(frame, 0u, 7u), 0x04u);
}

/*!
 * Test that at the fourth step of seed 1 the spark at x 6 and y 4 goes out at
 * layer 3, while the one at x 0 and y 7 rises on to layer 4.
 */
TEST_F(FireTest, PutsASparkOutByChance) {
  Fire fire;
  StepBy(fire, 4u);
  Frame frame;

  fire.Draw(frame);

  EXPECT_EQ(SparksAt(frame, 6u, 4u), 0x00u);
  EXPECT_EQ(SparksAt(frame, 0u, 7u), 0x10u);
}

/*!
 * Test that at the sixth step of seed 1 the spark that went out at the fourth
 * comes in again at layer 1, above x 3 and y 4.
 */
TEST_F(FireTest, LetsASparkThatWentOutComeInAgain) {
  Fire fire;
  StepBy(fire, 6u);
  Frame frame;

  fire.Draw(frame);

  EXPECT_EQ(SparksAt(frame, 6u, 4u), 0x00u);
  EXPECT_EQ(SparksAt(frame, 3u, 4u), 0x02u);
}

/*!
 * Test that a spark at the top layer is out at the next step, though the
 * chance would keep it, and so free to come in again at the step after.
 *
 * - At step 703 of seed 1 the spark at x 7 and y 2 is at layer 7.
 * - At step 704 its chance would let it rise, but it is out above the top.
 * - At step 705 it comes in again at layer 1, by chance above the same column.
 */
TEST_F(FireTest, PutsASparkOutAboveTheTopAtOnce) {
  Fire fire;
  StepBy(fire, 703u);
  Frame at_the_top;
  fire.Draw(at_the_top);
  fire.Step();
  Frame above_the_top;
  fire.Draw(above_the_top);

  fire.Step();
  Frame in_again;
  fire.Draw(in_again);

  EXPECT_EQ(SparksAt(at_the_top, 7u, 2u), 0x80u);
  EXPECT_EQ(SparksAt(above_the_top, 7u, 2u), 0x00u);
  EXPECT_EQ(SparksAt(in_again, 7u, 2u), 0x02u);
}

/*!
 * Test that of seed 1, over 2000 steps, each layer shows fewer sparks than the
 * one below it: a spark goes out the sooner the higher it gets, and few reach
 * the top.
 */
TEST_F(FireTest, PutsSparksOutTheSoonerTheHigherTheyGet) {
  Fire fire;

  std::vector<uint16_t> const counts{SparksPerLayer(fire, 2000u)};

  EXPECT_EQ(counts, (std::vector<uint16_t>{1657u, 1436u, 1078u, 660u, 329u,
                                           130u, 37u}));
}

/*!
 * Test that fire, which burns on and on, is never done: its end is the
 * Playlist's seconds.
 */
TEST(FireNeverDoneTest, IsNeverDone) {
  static_assert(!Fire::IsDone(), "fire burns on and on");
  EXPECT_FALSE(Fire::IsDone());
}

/*!
 * Test that a step takes 80 ms, also where the compiler computes it.
 */
TEST(FireNeverDoneTest, StepsEach80Milliseconds) {
  static_assert(Fire::GetMillisecondsPerStep() == 80u, "80 ms");
  EXPECT_EQ(Fire::GetMillisecondsPerStep(), 80u);
}

}  // namespace
}  // namespace ledcube
