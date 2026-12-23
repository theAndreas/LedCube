// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/effect/Fire.h"

#include <gtest/gtest.h>
#include <stdint.h>

#include <vector>

#include "ledcube/Frame.h"
#include "ledcube/animation/Animation.h"
#include "ledcube/picture/Picture.h"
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

  EXPECT_EQ(frame.GetVoxelsX(0, 0), 0x00u);
  EXPECT_EQ(frame.GetVoxelsZ(6, 5), 0x00u);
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

  EXPECT_EQ(frame.GetVoxelsX(0, 0), 0x19u);
  EXPECT_EQ(frame.GetVoxelsX(1, 0), 0x1Fu);
  EXPECT_EQ(frame.GetVoxelsX(2, 0), 0xEEu);
  EXPECT_EQ(frame.GetVoxelsX(3, 0), 0xDEu);
  EXPECT_EQ(frame.GetVoxelsX(4, 0), 0x1Cu);
  EXPECT_EQ(frame.GetVoxelsX(5, 0), 0xE1u);
  EXPECT_EQ(frame.GetVoxelsX(6, 0), 0x41u);
  EXPECT_EQ(frame.GetVoxelsX(7, 0), 0x7Eu);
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

  EXPECT_EQ(frame.GetVoxelsX(0, 0), 0x44u);
  EXPECT_EQ(frame.GetVoxelsX(1, 0), 0x77u);
  EXPECT_EQ(frame.GetVoxelsX(2, 0), 0xC0u);
  EXPECT_EQ(frame.GetVoxelsX(3, 0), 0xE2u);
  EXPECT_EQ(frame.GetVoxelsX(4, 0), 0xBDu);
  EXPECT_EQ(frame.GetVoxelsX(5, 0), 0x76u);
  EXPECT_EQ(frame.GetVoxelsX(6, 0), 0x84u);
  EXPECT_EQ(frame.GetVoxelsX(7, 0), 0xD8u);
}

/*!
 * Test that at the first step of seed 1 one of the six sparks comes in, at
 * layer 1 right above the embers, and nothing else is lit above them.
 */
TEST_F(FireTest, LetsSparksComeInAboveTheEmbers) {
  Fire fire;
  StepBy(fire, 1u);
  Frame frame;

  fire.Draw(frame);

  EXPECT_EQ(SparksAt(frame, 6u, 5u), 0x02u);
  EXPECT_EQ(frame.GetVoxelsX(0, 1), 0x00u);
  EXPECT_EQ(frame.GetVoxelsX(5, 1), 0x40u);
  EXPECT_EQ(frame.GetVoxelsX(7, 1), 0x00u);
}

/*!
 * Test that at the second step of seed 1 the spark has risen a layer, and a
 * second has come in at layer 1, above x 3 and y 4.
 */
TEST_F(FireTest, LetsASparkRiseALayerAStep) {
  Fire fire;
  StepBy(fire, 2u);
  Frame frame;

  fire.Draw(frame);

  EXPECT_EQ(SparksAt(frame, 6u, 5u), 0x04u);
  EXPECT_EQ(SparksAt(frame, 3u, 4u), 0x02u);
}

/*!
 * Test that at the fourth step of seed 1 the spark at x 6 and y 5 goes out at
 * layer 3, while the one at x 3 and y 4 rises on to layer 3.
 */
TEST_F(FireTest, PutsASparkOutByChance) {
  Fire fire;
  StepBy(fire, 4u);
  Frame frame;

  fire.Draw(frame);

  EXPECT_EQ(SparksAt(frame, 6u, 5u), 0x00u);
  EXPECT_EQ(SparksAt(frame, 3u, 4u), 0x08u);
}

/*!
 * Test that at the sixth step of seed 1 a spark comes in at layer 1, above x 0
 * and y 5, the seventh to come in: of the six, one that went out comes in
 * again.
 */
TEST_F(FireTest, LetsASparkThatWentOutComeInAgain) {
  Fire fire;
  StepBy(fire, 6u);
  Frame frame;

  fire.Draw(frame);

  EXPECT_EQ(SparksAt(frame, 0u, 5u), 0x02u);
}

/*!
 * Test that a spark at the top layer is out at the next step, though the
 * chance would keep it, and so free to come in again at the step after.
 *
 * - At step 2761 of seed 1 the spark at x 6 and y 2 is at layer 7.
 * - At step 2762 its chance would let it rise, but it is out above the top.
 * - At step 2763 it comes in again at layer 1, by chance above the same column.
 */
TEST_F(FireTest, PutsASparkOutAboveTheTopAtOnce) {
  Fire fire;
  StepBy(fire, 2761u);
  Frame at_the_top;
  fire.Draw(at_the_top);
  fire.Step();
  Frame above_the_top;
  fire.Draw(above_the_top);

  fire.Step();
  Frame in_again;
  fire.Draw(in_again);

  EXPECT_EQ(SparksAt(at_the_top, 6u, 2u), 0x80u);
  EXPECT_EQ(SparksAt(above_the_top, 6u, 2u), 0x00u);
  EXPECT_EQ(SparksAt(in_again, 6u, 2u), 0x02u);
}

/*!
 * Test that of seed 1, over 2000 steps, each layer shows fewer sparks than the
 * one below it: a spark goes out the sooner the higher it gets, and few reach
 * the top.
 */
TEST_F(FireTest, PutsSparksOutTheSoonerTheHigherTheyGet) {
  Fire fire;

  std::vector<uint16_t> const counts{SparksPerLayer(fire, 2000u)};

  EXPECT_EQ(counts, (std::vector<uint16_t>{1667u, 1437u, 1071u, 663u, 331u,
                                           106u, 28u}));
}

/*!
 * Test that it draws on a picture, as a Player does where the cube shows one.
 */
TEST_F(FireTest, DrawsAtLevels) {
  static_assert(internal::HasPictureDraw<Fire>::kValue,
                "Fire draws on a picture");
}

/*!
 * Test that a picture lit in full is dark before the first step.
 */
TEST_F(FireTest, ShowsNothingOnAPictureAtFirst) {
  Fire const fire;
  Picture picture;
  picture.Draw(Pen{kMaxLevel}, [](Frame& frame) { frame.SetVoxels(); });

  fire.Draw(picture);

  EXPECT_EQ(CountLit(picture), 0u);
}

/*!
 * Test that at the first step of seed 1 the embers of the row at y 0, lit as
 * 0x19, are each at a level of chance: 3, 5 and 2 at x 0, 3 and 4.
 */
TEST_F(FireTest, LightsEachEmberAtALevelOfChance) {
  Fire fire;
  StepBy(fire, 1u);
  Picture picture;

  fire.Draw(picture);

  EXPECT_EQ(EmbersAt(picture, 0u),
            (std::vector<uint8_t>{3u, 0u, 0u, 5u, 2u, 0u, 0u, 0u}));
}

/*!
 * Test that of seed 1, over 20 steps, half the embers are dark, and the others
 * spread over every level from 1 to the full.
 */
TEST_F(FireTest, LightsTheEmbersAtEveryLevel) {
  Fire fire;

  std::vector<uint16_t> const counts{EmbersPerLevel(fire, 20u)};

  EXPECT_EQ(counts, (std::vector<uint16_t>{640u, 63u, 65u, 61u, 52u, 73u, 72u,
                                           67u, 57u, 61u, 69u}));
}

/*!
 * Test that of seed 1, over 20 steps, a frame shows lit each ember a picture
 * shows at any level, and no other.
 */
TEST_F(FireTest, LightsOnAFrameTheEmbersLitAtAnyLevel) {
  Fire fire;

  uint16_t const unlike{CountUnlikeOver(fire, 20u)};

  EXPECT_EQ(unlike, 0u);
}

/*!
 * Test that at the sixth step of seed 1 each spark is a level darker for each
 * layer it has risen: at layer 1 at the full level, at 2 at 9, at 5 at 6.
 */
TEST_F(FireTest, DimsASparkALevelALayer) {
  Fire fire;
  StepBy(fire, 6u);
  Picture picture;

  fire.Draw(picture);

  EXPECT_EQ(picture.GetVoxel(0u, 5u, 1u), kMaxLevel);
  EXPECT_EQ(picture.GetVoxel(5u, 1u, 2u), 9u);
  EXPECT_EQ(picture.GetVoxel(3u, 4u, 5u), 6u);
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
 * Test that a step takes 80 ms where it is made with no time of its own.
 */
TEST(FireNeverDoneTest, StepsEach80Milliseconds) {
  Fire const effect{};

  EXPECT_EQ(effect.GetMillisecondsPerStep(), 80u);
}

/*!
 * Test that a step takes the time it is made with.
 */
TEST(FireNeverDoneTest, StepsEachTimeItIsMadeWith) {
  Fire const effect{25u};

  EXPECT_EQ(effect.GetMillisecondsPerStep(), 25u);
}

}  // namespace
}  // namespace ledcube
