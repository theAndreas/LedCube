// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/effect/TurningSlices.h"

#include <gtest/gtest.h>
#include <stdint.h>

#include "ledcube/Frame.h"
#include "ledcube/animation/Animation.h"
#include "ledcube/graphics/transform.h"
#include "test/support/fixtures/unit/ledcube/effect/TurningSlicesFixture.h"
#include "test/support/frames.h"

namespace ledcube {
namespace {

/*!
 * Test that each circle moves at as many steps of a quarter turn as its edge
 * is long, spread over the turn, and at the last step: the outer at each of
 * the 7, the innermost at the last alone.
 */
TEST_P(TurningCircleTest, MovesAtTheStepsOfItsEdge) {
  TurningCircle const circle{GetParam()};

  EXPECT_EQ(internal::StepsMovingOf(circle.circle), circle.steps);
}

INSTANTIATE_TEST_SUITE_P(EachCircle, TurningCircleTest,
                         ::testing::Values(TurningCircle{1u, 0x7Fu},
                                           TurningCircle{2u, 0x76u},
                                           TurningCircle{3u, 0x54u},
                                           TurningCircle{4u, 0x40u}),
                         TurningCircleName);

/*!
 * Test that each step of a quarter turn moves those circles of the slice's
 * planes that move at it alone: the outer circle at the first, all four at
 * the last, so that the inner ones do not arrive early.
 */
TEST_P(TurningStepTest, MovesTheCirclesOfTheStep) {
  TurningStep const step{GetParam()};
  internal::Slice const slice{Plane{Axis::kY, 2u},
                              RotationDirection::kCounterclockwise};
  Frame const frame{internal::FrameOfChance()};
  Frame turned{frame};

  internal::TurnSliceAt(turned, slice, step.step);

  EXPECT_EQ(CountDiffering(turned, ShiftedCircles(frame, slice, step.circles)),
            0u);
}

INSTANTIATE_TEST_SUITE_P(
    EachStep, TurningStepTest,
    ::testing::Values(TurningStep{0u, 0x01u}, TurningStep{1u, 0x03u},
                      TurningStep{2u, 0x07u}, TurningStep{3u, 0x01u},
                      TurningStep{4u, 0x07u}, TurningStep{5u, 0x03u},
                      TurningStep{6u, 0x0Fu}),
    TurningStepName);

/*!
 * Test that the steps of a quarter turn turn the slice as a quarter turn of
 * each of its planes at once does, and leave the other planes as they are.
 */
TEST_P(TurningSliceTest, TurnsTheSliceAQuarterInSevenSteps) {
  internal::Slice const slice{GetParam()};
  Frame const frame{internal::FrameOfChance()};

  Frame const turned{TurnedInSteps(frame, slice)};

  EXPECT_EQ(CountDiffering(turned, RotatedSlice(frame, slice)), 0u);
  EXPECT_GT(CountDiffering(turned, frame), 0u);
}

INSTANTIATE_TEST_SUITE_P(
    SomeSlices, TurningSliceTest,
    ::testing::Values(
        internal::Slice{Plane{Axis::kX, 0u}, RotationDirection::kClockwise},
        internal::Slice{Plane{Axis::kY, 6u},
                        RotationDirection::kCounterclockwise},
        internal::Slice{Plane{Axis::kZ, 2u}, RotationDirection::kClockwise}),
    TurningSliceName);

/*!
 * Test that of 600 slices of chance each axis, slice of 2 and direction comes
 * up, and every slice starts at a plane that starts a slice of 2.
 */
TEST_F(TurningSlicesTest, DrawsEverySliceByChance) {
  TurningDraws const draws{TurningDrawsOf(600u)};

  EXPECT_EQ(draws.drawn, 0x00FFFFFFu);
  EXPECT_EQ(draws.astray, 0u);
}

/*!
 * Test that of 40 frames of chance some voxel in 4 is lit, 5120 of 20480, and
 * each voxel in some.
 */
TEST_F(TurningSlicesTest, LightsAVoxelInFourOfChance) {
  TurningFrames const frames{TurningFramesOf(40u)};

  EXPECT_GT(frames.lit, 4800u);
  EXPECT_LT(frames.lit, 5440u);
  EXPECT_EQ(CountLit(frames.ever), 512u);
}

/*!
 * Test that TurningSlices has the members a Player calls, of the types
 * Animation.h names, as the compiler checks.
 */
TEST_F(TurningSlicesTest, MeetsTheContractOfAnAnimation) {
  static_assert(internal::IsAnimation<TurningSlices>::kValue,
                "TurningSlices is an animation a Player can play");
}

/*!
 * Test that a frame lit in full is dark before the first step, which lights
 * the voxels.
 */
TEST_F(TurningSlicesTest, ShowsNothingAtFirst) {
  TurningSlices const slices;
  Frame frame;
  frame.SetVoxels();

  slices.Draw(frame);

  EXPECT_EQ(CountLit(frame), 0u);
}

/*!
 * Test that the first step lights some voxel in 4 of chance, 128 of 512.
 */
TEST_F(TurningSlicesTest, LightsTheVoxelsAtTheFirstStep) {
  TurningSlices slices;

  Frame const frame{DrawnAfter(slices, 1u)};

  EXPECT_GT(CountLit(frame), 90u);
  EXPECT_LT(CountLit(frame), 170u);
}

/*!
 * Test that the 7 steps after the first turn a slice a quarter, which moves
 * some voxels.
 */
TEST_F(TurningSlicesTest, TurnsASliceAQuarterInSevenSteps) {
  TurningSlices slices;
  Frame const before{DrawnAfter(slices, 1u)};

  Frame const turned{DrawnAfter(slices, 7u)};

  EXPECT_NE(TurnedSlicesOf(before, turned), 0u);
  EXPECT_GT(CountDiffering(before, turned), 0u);
}

/*!
 * Test that the cube rests 5 steps after a quarter turn, and the step after
 * starts the next.
 */
TEST_F(TurningSlicesTest, RestsFiveStepsBeforeTheNextTurn) {
  TurningSlices slices;
  Frame const turned{DrawnAfter(slices, 1u + 7u)};
  Frame const rested{DrawnAfter(slices, 5u)};

  Frame const next{DrawnAfter(slices, 1u)};

  EXPECT_EQ(CountDiffering(turned, rested), 0u);
  EXPECT_GT(CountDiffering(rested, next), 0u);
}

/*!
 * Test that over 200 turns each turns a slice a quarter and rests, the cube
 * keeping as many voxels lit as it lit at first, and every slice turns either
 * way.
 */
TEST_F(TurningSlicesTest, TurnsSliceAfterSlice) {
  TurningSlices slices;

  TurningRun const run{TurningRunOf(slices, 200u)};

  EXPECT_EQ(run.not_turned, 0u);
  EXPECT_EQ(run.not_resting, 0u);
  EXPECT_EQ(run.not_kept, 0u);
  EXPECT_EQ(run.turned, 0x00FFFFFFu);
}

/*!
 * Test that the slices are never done, also where the compiler asks.
 */
TEST_F(TurningSlicesTest, IsNeverDone) {
  static_assert(!TurningSlices::IsDone(), "never done");
  EXPECT_FALSE(TurningSlices::IsDone());
}

/*!
 * Test that a step takes 40 ms where it is made with no time of its own.
 */
TEST_F(TurningSlicesTest, StepsEach40Milliseconds) {
  TurningSlices const effect{};

  EXPECT_EQ(effect.GetMillisecondsPerStep(), 40u);
}

/*!
 * Test that a step takes the time it is made with.
 */
TEST_F(TurningSlicesTest, StepsEachTimeItIsMadeWith) {
  TurningSlices const effect{25u};

  EXPECT_EQ(effect.GetMillisecondsPerStep(), 25u);
}

}  // namespace
}  // namespace ledcube
