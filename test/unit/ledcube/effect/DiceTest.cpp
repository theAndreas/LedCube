// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/effect/Dice.h"

#include <gtest/gtest.h>
#include <stdint.h>

#include "ledcube/Frame.h"
#include "ledcube/animation/Animation.h"
#include "test/support/fixtures/unit/ledcube/effect/DiceFixture.h"
#include "test/support/frames.h"

namespace ledcube {
namespace {

/*!
 * Test that the pips of each number lie in the grid of 3 x 3 pips of 2 x 2
 * voxels within the face's edges, as on a die: 2 and 3 along a diagonal, 6 in
 * two columns of three.
 */
TEST_P(DicePipsTest, DrawsThePipsOfTheNumber) {
  DicePips const& pips{GetParam()};

  EXPECT_EQ(PipsOnTheFront(pips.number), pips.face);
}

INSTANTIATE_TEST_SUITE_P(
    EachNumber, DicePipsTest,
    ::testing::Values(
        DicePips{1u,
                 {{"........", "........", "........", "...##...", "...##...",
                   "........", "........", "........"}}},
        DicePips{2u,
                 {{"........", ".....##.", ".....##.", "........", "........",
                   ".##.....", ".##.....", "........"}}},
        DicePips{3u,
                 {{"........", ".....##.", ".....##.", "...##...", "...##...",
                   ".##.....", ".##.....", "........"}}},
        DicePips{4u,
                 {{"........", ".##..##.", ".##..##.", "........", "........",
                   ".##..##.", ".##..##.", "........"}}},
        DicePips{5u,
                 {{"........", ".##..##.", ".##..##.", "...##...", "...##...",
                   ".##..##.", ".##..##.", "........"}}},
        DicePips{6u,
                 {{"........", ".##..##.", ".##..##.", ".##..##.", ".##..##.",
                   ".##..##.", ".##..##.", "........"}}}),
    DicePipsName);

/*!
 * Test that the die at the start shows 1 on top, 2 at the front and 3 on the
 * right, and on each face opposite them the rest to 7.
 */
TEST_P(DiceFaceTest, ShowsTheNumberOfTheFaceAtTheStart) {
  DiceFace const face{GetParam()};

  EXPECT_EQ(NumberOn(internal::NewDie(), face.face), face.number);
}

INSTANTIATE_TEST_SUITE_P(EachFace, DiceFaceTest,
                         ::testing::Values(DiceFace{Plane{Axis::kZ, 7u}, 1u},
                                           DiceFace{Plane{Axis::kX, 0u}, 2u},
                                           DiceFace{Plane{Axis::kY, 7u}, 3u},
                                           DiceFace{Plane{Axis::kY, 0u}, 4u},
                                           DiceFace{Plane{Axis::kX, 7u}, 5u},
                                           DiceFace{Plane{Axis::kZ, 0u}, 6u}),
                         DiceFaceName);

/*!
 * Test that the die at the start lights the twelve edges of the cube and the
 * 21 pips, 80 and 84 voxels, and nothing inside: the row along x through the
 * middle lights only the middle pip of the 5 at the back, at x = 7.
 */
TEST_F(DiceTest, LightsTheEdgesAndThePipsAlone) {
  Frame const die{internal::NewDie()};

  EXPECT_EQ(CountLit(die), 164u);
  EXPECT_EQ(die.GetVoxelsX(0u, 0u), 0xFFu);
  EXPECT_EQ(die.GetVoxelsY(7u, 7u), 0xFFu);
  EXPECT_EQ(die.GetVoxelsZ(0u, 7u), 0xFFu);
  EXPECT_EQ(die.GetVoxelsX(3u, 3u), 0x80u);
}

/*!
 * Test that of 300 throws each count of turns from 8 to 12 is drawn, and no
 * other.
 */
TEST_F(DiceTest, DrawsEightToTwelveTurns) {
  EXPECT_EQ(TurnsDrawnOf(300u), 0x00001F00u);
}

/*!
 * Test that of 200 tumbles each is a quarter turn about x or y, each of the
 * four comes up, and none about z, which would leave the number on top.
 */
TEST_F(DiceTest, TumblesAQuarterAboutXOrY) {
  DiceTumbles const tumbles{TumblesOf(200u)};

  EXPECT_EQ(tumbles.made, 0x0Fu);
  EXPECT_EQ(tumbles.astray, 0u);
}

/*!
 * Test that Dice has the members a Player calls, of the types Animation.h
 * names, as the compiler checks.
 */
TEST_F(DiceTest, MeetsTheContractOfAnAnimation) {
  static_assert(internal::IsAnimation<Dice>::kValue,
                "Dice is an animation a Player can play");
}

/*!
 * Test that a frame lit in full is dark before the first step, which sets the
 * die down, and the die is not done.
 */
TEST_F(DiceTest, ShowsNothingAtFirst) {
  Dice const dice;
  Frame frame;
  frame.SetVoxels();

  dice.Draw(frame);

  EXPECT_EQ(CountLit(frame), 0u);
  EXPECT_FALSE(dice.IsDone());
}

/*!
 * Test that the first step sets the die down as it lies at the start, the
 * front face with its 2 within its edges.
 */
TEST_F(DiceTest, SetsTheDieDownAtTheFirstStep) {
  Dice dice;

  Frame const frame{DrawnAfter(dice, 1u)};

  EXPECT_EQ(CountDiffering(frame, internal::NewDie()), 0u);
  EXPECT_EQ(FrontFaceOf(frame),
            (FacePicture{{"########", "#....###", "#....###", "#......#",
                          "#......#", "###....#", "###....#", "########"}}));
}

/*!
 * Test that the die lies still for the first pause, 2 steps, and turns at the
 * step after the first: at the third.
 */
TEST_F(DiceTest, TurnsFirstAfterTwoSteps) {
  Dice dice;
  Frame const set_down{DrawnAfter(dice, 1u)};

  Frame const paused{DrawnAfter(dice, 1u)};
  Frame const turned{DrawnAfter(dice, 1u)};

  EXPECT_EQ(CountDiffering(paused, set_down), 0u);
  EXPECT_GT(CountDiffering(turned, set_down), 0u);
}

/*!
 * Test that of 200 throws each pauses a step longer before each turn than
 * before the one before, the first 2 steps, so that it tumbles ever slower.
 */
TEST_F(DiceTest, TumblesEverSlower) {
  DiceThrows const throws{ThrowsOf(200u, DiceFirstPause{2u})};

  EXPECT_EQ(throws.wrong_pauses, 0u);
}

/*!
 * Test that of 200 throws each keeps the die whole at each turn: its 164
 * voxels lit, the edges and the pips turned as one.
 */
TEST_F(DiceTest, KeepsTheDieWholeAtEachTurn) {
  DiceThrows const throws{ThrowsOf(200u, DiceFirstPause{2u})};

  EXPECT_EQ(throws.fewest_lit, 164u);
  EXPECT_EQ(throws.most_lit, 164u);
}

/*!
 * Test that of 200 throws each rests 60 steps, 3 s, after its last turn before
 * it is done.
 */
TEST_F(DiceTest, RestsSixtyStepsAfterTheLastTurn) {
  DiceThrows const throws{ThrowsOf(200u, DiceFirstPause{2u})};

  EXPECT_EQ(throws.shortest_rest, 60u);
  EXPECT_EQ(throws.longest_rest, 60u);
}

/*!
 * Test that of 200 throws the shortest, of 8 turns, is done after 105 steps,
 * 5.25 s, and the longest, of 12, after 151, 7.55 s: the first step, the
 * pauses of 2 steps on and the rest of 60.
 */
TEST_F(DiceTest, IsDoneAfter105To151Steps) {
  DiceThrows const throws{ThrowsOf(200u, DiceFirstPause{2u})};

  EXPECT_EQ(throws.fewest_steps, 105u);
  EXPECT_EQ(throws.most_steps, 151u);
}

/*!
 * Test that of 600 throws each number comes up about as often, some 100
 * times, and the die shows a number on top at each.
 */
TEST_F(DiceTest, ComesToRestWithANumberOfChanceOnTop) {
  DiceThrows const throws{ThrowsOf(600u, DiceFirstPause{2u})};

  EXPECT_EQ(throws.tops[0], 0u);
  EXPECT_GT(throws.tops[1], 70u);
  EXPECT_LT(throws.tops[1], 130u);
  EXPECT_GT(throws.tops[2], 70u);
  EXPECT_LT(throws.tops[2], 130u);
  EXPECT_GT(throws.tops[3], 70u);
  EXPECT_LT(throws.tops[3], 130u);
  EXPECT_GT(throws.tops[4], 70u);
  EXPECT_LT(throws.tops[4], 130u);
  EXPECT_GT(throws.tops[5], 70u);
  EXPECT_LT(throws.tops[5], 130u);
  EXPECT_GT(throws.tops[6], 70u);
  EXPECT_LT(throws.tops[6], 130u);
}

/*!
 * Test that a step takes 50 ms where it is made with no time of its own.
 */
TEST_F(DiceTest, StepsEach50Milliseconds) {
  Dice const effect{};

  EXPECT_EQ(effect.GetMillisecondsPerStep(), 50u);
}

/*!
 * Test that a step takes the time it is made with.
 */
TEST_F(DiceTest, StepsEachTimeItIsMadeWith) {
  Dice const effect{25u};

  EXPECT_EQ(effect.GetMillisecondsPerStep(), 25u);
}

/*!
 * Test that a step after the die is done changes nothing: it stays done, with
 * the same number on top.
 */
TEST_F(DiceTest, StaysAtRestOnceDone) {
  Dice dice;
  DiceThrow const done{ThrowOf(dice, DiceFirstPause{2u})};
  Frame before;
  dice.Draw(before);

  Frame const after{DrawnAfter(dice, 1u)};

  EXPECT_TRUE(dice.IsDone());
  EXPECT_EQ(CountDiffering(after, before), 0u);
  EXPECT_EQ(NumberOn(after, Plane{Axis::kZ, 7u}), done.top);
}

}  // namespace
}  // namespace ledcube
