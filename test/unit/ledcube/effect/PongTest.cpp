// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/effect/Pong.h"

#include <gtest/gtest.h>
#include <stdint.h>

#include "ledcube/Frame.h"
#include "ledcube/animation/Animation.h"
#include "test/support/fixtures/unit/ledcube/effect/PongFixture.h"
#include "test/support/frames.h"

namespace ledcube {
namespace {

/*!
 * Test that a paddle covers the 3 x 3 voxels from its corner, and none beside
 * them along x or z.
 */
TEST_P(PongCoverTest, CoversTheVoxelsOfItsSquare) {
  PongCover const cover{GetParam()};

  EXPECT_EQ(internal::Covers(cover.paddle, cover.place), cover.covered);
}

INSTANTIATE_TEST_SUITE_P(
    AboutAPaddleAt2And3, PongCoverTest,
    ::testing::Values(
        PongCover{internal::Paddle{2u, 3u}, internal::FacePlace{2u, 3u}, true},
        PongCover{internal::Paddle{2u, 3u}, internal::FacePlace{4u, 5u}, true},
        PongCover{internal::Paddle{2u, 3u}, internal::FacePlace{1u, 3u}, false},
        PongCover{internal::Paddle{2u, 3u}, internal::FacePlace{5u, 3u}, false},
        PongCover{internal::Paddle{2u, 3u}, internal::FacePlace{2u, 2u}, false},
        PongCover{internal::Paddle{2u, 3u}, internal::FacePlace{2u, 6u},
                  false}),
    PongCoverName);

/*!
 * Test that a paddle moves a voxel along x and along z toward where it is
 * centred on the ball, and stays where it is centred already or the face
 * ends.
 */
TEST_P(PongFollowTest, MovesAVoxelTowardTheBall) {
  PongFollow const follow{GetParam()};

  internal::Paddle const followed{internal::Follow(follow.paddle, follow.ball)};

  EXPECT_EQ(followed.x, follow.followed.x);
  EXPECT_EQ(followed.z, follow.followed.z);
}

INSTANTIATE_TEST_SUITE_P(
    SomeBalls, PongFollowTest,
    ::testing::Values(
        PongFollow{internal::Paddle{0u, 5u}, internal::FacePlace{7u, 0u},
                   internal::Paddle{1u, 4u}},
        PongFollow{internal::Paddle{3u, 1u}, internal::FacePlace{1u, 4u},
                   internal::Paddle{2u, 2u}},
        PongFollow{internal::Paddle{2u, 2u}, internal::FacePlace{3u, 3u},
                   internal::Paddle{2u, 2u}},
        PongFollow{internal::Paddle{0u, 0u}, internal::FacePlace{0u, 1u},
                   internal::Paddle{0u, 0u}},
        PongFollow{internal::Paddle{5u, 5u}, internal::FacePlace{7u, 6u},
                   internal::Paddle{5u, 5u}}),
    PongFollowName);

/*!
 * Test that of 700 sideways speeds each from 3 quarters one way to 3 the
 * other is drawn, and none beyond.
 */
TEST_F(PongTest, DrawsSidewaysSpeedsOfUpToThreeQuarters) {
  PongSideways const sideways{SidewaysOf(700u)};

  EXPECT_EQ(sideways.drawn, 0x0FE0u);
  EXPECT_EQ(sideways.astray, 0u);
}

/*!
 * Test that Pong has the members a Player calls, of the types Animation.h
 * names, as the compiler checks.
 */
TEST_F(PongTest, MeetsTheContractOfAnAnimation) {
  static_assert(internal::IsAnimation<Pong>::kValue,
                "Pong is an animation a Player can play");
}

/*!
 * Test that a frame lit in full is dark before the first step, which serves
 * the first ball, and the game is not done.
 */
TEST_F(PongTest, ShowsNothingAtFirst) {
  Pong const pong;
  Frame frame;
  frame.SetVoxels();

  pong.Draw(frame);

  EXPECT_EQ(CountLit(frame), 0u);
  EXPECT_FALSE(pong.IsDone());
}

/*!
 * Test that the first step serves the ball from the middle, half between the
 * voxels 3 and 4 along each axis, so that it shows at those it flies toward,
 * seeded with 1 to the left: the voxel at 4, 3, 4, between the two paddles,
 * each centred on the middle, 3 x 3 voxels from 3 to 5 along x and z on its
 * face.
 */
TEST_F(PongTest, ServesFromTheMiddleAtTheFirstStep) {
  Pong pong;

  Frame const frame{DrawnAfter(pong, 1u)};

  EXPECT_EQ(CountLit(frame), 19u);
  EXPECT_EQ(frame.GetVoxel(4u, 3u, 4u), 1u);
  EXPECT_EQ(frame.GetVoxelsX(0u, 3u), 0x38u);
  EXPECT_EQ(frame.GetVoxelsX(0u, 5u), 0x38u);
  EXPECT_EQ(frame.GetVoxelsX(7u, 3u), 0x38u);
  EXPECT_EQ(frame.GetVoxelsX(7u, 5u), 0x38u);
}

/*!
 * Test that the ball flies a voxel toward a paddle in two steps, half a
 * voxel each: seeded with 1, from y 3 to 2, toward the left.
 */
TEST_F(PongTest, FliesAVoxelTowardAPaddleInTwoSteps) {
  Pong pong;
  Frame const served{DrawnAfter(pong, 1u)};

  Frame const flown{DrawnAfter(pong, 2u)};

  EXPECT_EQ(CountLitAtY(served, 3u), 1u);
  EXPECT_EQ(CountLitAtY(flown, 3u), 0u);
  EXPECT_EQ(CountLitAtY(flown, 2u), 1u);
}

/*!
 * Test that of 100 serves some go toward the left face and some toward the
 * right, by chance, each a voxel on from the middle after two steps more: at
 * y 2 or 5.
 */
TEST_F(PongTest, ServesTowardAFaceOfChance) {
  PongServes const serves{ServesOf(100u)};

  EXPECT_EQ(serves.to_the_left + serves.to_the_right, 100u);
  EXPECT_GT(serves.to_the_left, 35u);
  EXPECT_GT(serves.to_the_right, 35u);
}

/*!
 * Test that the paddles stay where they are while the ball flies through the
 * middle, 2 steps after the serve, more than a voxel and a half from the
 * voxels beside them.
 */
TEST_F(PongTest, WaitsForTheBallToComeNear) {
  Pong pong;

  Frame const frame{DrawnAfter(pong, 3u)};

  EXPECT_EQ(PaddleAt(frame, 0u).x, 3u);
  EXPECT_EQ(PaddleAt(frame, 0u).z, 3u);
  EXPECT_EQ(PaddleAt(frame, 7u).x, 3u);
  EXPECT_EQ(PaddleAt(frame, 7u).z, 3u);
}

/*!
 * Test that a miss lights its face whole for 3 steps, then not for 3, twice,
 * and the next ball is served at the 13th step, the face dark.
 */
TEST_F(PongTest, FlashesTheFaceOfAMissTwice) {
  Pong pong;

  EXPECT_EQ(FlashOfTheFirstMiss(pong), 0x01C7u);
}

/*!
 * Test that in 100 games the face that flashes at a miss is that of the
 * paddle the ball passed, the left one where the ball was at y 1, the right
 * one at y 6.
 */
TEST_F(PongTest, FlashesTheFaceOfThePaddleThatMissed) {
  PongGames const games{GamesOf(100u, PongStepsWithin{0u, 60000u})};

  EXPECT_EQ(games.not_its_face, 0u);
}

/*!
 * Test that in 100 games the ball is served anew after each of the first two
 * misses, at the step after the flashes, from the middle: at a voxel from 3
 * to 4 along each axis.
 */
TEST_F(PongTest, ServesAnewFromTheMiddleAfterAMiss) {
  PongGames const games{GamesOf(100u, PongStepsWithin{0u, 60000u})};

  EXPECT_EQ(games.served_anew, 200u);
  EXPECT_EQ(games.not_from_the_middle, 0u);
}

/*!
 * Test that of 100 games each is done after its third miss, not before and
 * not later.
 */
TEST_F(PongTest, IsDoneAfterThreeMisses) {
  PongGames const games{GamesOf(100u, PongStepsWithin{0u, 60000u})};

  EXPECT_EQ(games.not_three_misses, 0u);
}

/*!
 * Test that in 100 games the ball is a voxel between the faces at each step
 * but those of a miss's flashes.
 */
TEST_F(PongTest, KeepsTheBallAVoxelBetweenThePaddles) {
  PongGames const games{GamesOf(100u, PongStepsWithin{0u, 60000u})};

  EXPECT_EQ(games.not_a_ball, 0u);
}

/*!
 * Test that in 100 games the ball shows 2 steps at each y it flies through,
 * half a voxel a step, beside a paddle as between them, where a place half
 * between two voxels shows the one it flies toward.
 */
TEST_F(PongTest, ShowsTheBallTwoStepsAtEachVoxelAcross) {
  PongGames const games{GamesOf(100u, PongStepsWithin{0u, 60000u})};

  EXPECT_EQ(games.uneven_runs, 0u);
}

/*!
 * Test that in 100 games each face holds its paddle whole, 9 voxels, at each
 * step but those of a miss's flashes.
 */
TEST_F(PongTest, KeepsThePaddlesWholeOnTheirFaces) {
  PongGames const games{GamesOf(100u, PongStepsWithin{0u, 60000u})};

  EXPECT_EQ(games.not_a_paddle, 0u);
}

/*!
 * Test that in 100 games no paddle moves more than a voxel along x or z in a
 * step.
 */
TEST_F(PongTest, MovesAPaddleAVoxelAtMostAStep) {
  PongGames const games{GamesOf(100u, PongStepsWithin{0u, 60000u})};

  EXPECT_EQ(games.jumps, 0u);
}

/*!
 * Test that of 200 games most, some 9 in 10, are done within 8 to 53 s, 200 to
 * 1325 steps, as docs/effects.md gives.
 */
TEST_F(PongTest, IsDoneMostlyWithin8To53Seconds) {
  PongGames const games{GamesOf(200u, PongStepsWithin{200u, 1325u})};

  EXPECT_GT(games.within, 160u);
}

/*!
 * Test that a step takes 40 ms where it is made with no time of its own.
 */
TEST_F(PongTest, StepsEach40Milliseconds) {
  Pong const effect;

  EXPECT_EQ(effect.GetMillisecondsPerStep(), 40u);
}

/*!
 * Test that a step takes the time it is made with.
 */
TEST_F(PongTest, StepsEachTimeItIsMadeWith) {
  Pong const effect{25u};

  EXPECT_EQ(effect.GetMillisecondsPerStep(), 25u);
}

/*!
 * Test that a step after the game is done changes nothing: it stays done,
 * the paddles where they were and no ball.
 */
TEST_F(PongTest, StaysAsItEndedOnceDone) {
  Pong pong;
  PongGame const game{GameOf(pong)};
  Frame before;
  pong.Draw(before);

  Frame const after{DrawnAfter(pong, 1u)};

  EXPECT_EQ(game.misses, 3u);
  EXPECT_TRUE(pong.IsDone());
  EXPECT_EQ(CountDiffering(after, before), 0u);
  EXPECT_EQ(CountLitBetween(after), 0u);
}

}  // namespace
}  // namespace ledcube
