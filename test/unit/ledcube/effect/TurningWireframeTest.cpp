// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/effect/TurningWireframe.h"

#include <gtest/gtest.h>
#include <stdint.h>

#include "ledcube/Frame.h"
#include "ledcube/animation/Animation.h"
#include "test/support/fixtures/unit/ledcube/effect/TurningWireframeFixture.h"
#include "test/support/frames.h"

namespace ledcube {
namespace {

/*!
 * Test that TurningWireframe has the members a Player calls, of the types
 * Animation.h names, as the compiler checks.
 */
TEST(TurningWireframeTest, MeetsTheContractOfAnAnimation) {
  static_assert(internal::IsAnimation<TurningWireframe>::kValue,
                "TurningWireframe is an animation a Player can play");
}

/*!
 * Test that before a step the cube stands square to the axes, its corners at
 * 1 and 6, so that its 12 edges light 56 voxels.
 */
TEST(TurningWireframeTest, StartsAsACubeSquareToTheAxes) {
  TurningWireframe const wireframe;
  Frame frame;

  wireframe.Draw(frame);

  EXPECT_EQ(CountLit(frame), 56u);
  EXPECT_EQ(frame.GetVoxelsX(1, 1), 0x7Eu);
  EXPECT_EQ(frame.GetVoxelsX(6, 6), 0x7Eu);
  EXPECT_EQ(frame.GetVoxelsX(3, 1), 0x42u);
  EXPECT_EQ(frame.GetVoxelsX(3, 3), 0x00u);
}

/*!
 * Test that drawing on a frame lit in full darkens all of it but the edges.
 */
TEST(TurningWireframeTest, DarkensWhatItFindsFirst) {
  TurningWireframe const wireframe;
  Frame frame;
  frame.SetVoxels();

  wireframe.Draw(frame);

  EXPECT_EQ(CountLit(frame), 56u);
}

/*!
 * Test that 16 steps turn the cube by 32 of 256 about z and by 48 about x at
 * once, which puts its corners where a model of the turns outside the
 * library puts them.
 */
TEST(TurningWireframeTest, TurnsTheCubeAboutTwoAxesAtOnce) {
  TurningWireframe wireframe;
  StepBy(wireframe, 16u);
  Frame frame;

  wireframe.Draw(frame);

  EXPECT_EQ(frame.GetVoxel(1, 3, 1), 1u);
  EXPECT_EQ(frame.GetVoxel(4, 6, 1), 1u);
  EXPECT_EQ(frame.GetVoxel(0, 4, 5), 1u);
  EXPECT_EQ(frame.GetVoxel(3, 7, 5), 1u);
  EXPECT_EQ(frame.GetVoxel(4, 0, 2), 1u);
  EXPECT_EQ(frame.GetVoxel(7, 3, 2), 1u);
  EXPECT_EQ(frame.GetVoxel(3, 1, 6), 1u);
  EXPECT_EQ(frame.GetVoxel(6, 4, 6), 1u);
  EXPECT_EQ(frame.GetVoxel(1, 1, 1), 0u);
}

/*!
 * Test that after 64 steps, half a turn about z and three quarters about x,
 * the cube stands square to the axes again, as before the first.
 */
TEST(TurningWireframeTest, SquaresTheCubeAgainAfter64Steps) {
  TurningWireframe wireframe;
  StepBy(wireframe, 64u);
  Frame frame;

  wireframe.Draw(frame);

  EXPECT_EQ(CountLit(frame), 56u);
  EXPECT_EQ(frame.GetVoxelsX(1, 1), 0x7Eu);
  EXPECT_EQ(frame.GetVoxelsX(6, 6), 0x7Eu);
}

/*!
 * Test that the last step of the cube's round, the 255th, still shows the
 * cube: its corners where a model of the turns puts them, and nothing at x 7,
 * where the octahedron has a corner.
 */
TEST(TurningWireframeTest, TurnsTheCubeTillTheLastStepOfItsRound) {
  TurningWireframe wireframe;
  StepBy(wireframe, kStepsPerRound - 1u);
  Frame frame;

  wireframe.Draw(frame);

  EXPECT_EQ(frame.GetVoxel(1, 1, 2), 1u);
  EXPECT_EQ(frame.GetVoxel(5, 1, 2), 1u);
  EXPECT_EQ(frame.GetVoxel(2, 5, 1), 1u);
  EXPECT_EQ(frame.GetVoxel(6, 5, 1), 1u);
  EXPECT_EQ(frame.GetVoxel(1, 2, 6), 1u);
  EXPECT_EQ(frame.GetVoxel(5, 2, 6), 1u);
  EXPECT_EQ(frame.GetVoxel(2, 6, 5), 1u);
  EXPECT_EQ(frame.GetVoxel(6, 6, 5), 1u);
  EXPECT_EQ(frame.GetVoxel(7, 4, 4), 0u);
}

/*!
 * Test that after the cube's round of 256 steps the octahedron follows,
 * square to the axes: its corners at the middle of each face, as 4, the
 * middle, rounds up, and an edge from x 7 to y 7 lit between them.
 */
TEST(TurningWireframeTest, TurnsTheOctahedronAfterTheCube) {
  TurningWireframe wireframe;
  StepBy(wireframe, kStepsPerRound);
  Frame frame;

  wireframe.Draw(frame);

  EXPECT_EQ(frame.GetVoxel(7, 4, 4), 1u);
  EXPECT_EQ(frame.GetVoxel(0, 4, 4), 1u);
  EXPECT_EQ(frame.GetVoxel(4, 7, 4), 1u);
  EXPECT_EQ(frame.GetVoxel(4, 0, 4), 1u);
  EXPECT_EQ(frame.GetVoxel(4, 4, 7), 1u);
  EXPECT_EQ(frame.GetVoxel(4, 4, 0), 1u);
  EXPECT_EQ(frame.GetVoxel(6, 5, 4), 1u);
  EXPECT_EQ(frame.GetVoxel(4, 4, 4), 0u);
  EXPECT_EQ(frame.GetVoxel(1, 1, 1), 0u);
}

/*!
 * Test that the octahedron turns as the cube did, by 16 steps of its own
 * round to where a model of the turns puts its corners.
 */
TEST(TurningWireframeTest, TurnsTheOctahedronAboutTwoAxesAtOnce) {
  TurningWireframe wireframe;
  StepBy(wireframe, kStepsPerRound + 16u);
  Frame frame;

  wireframe.Draw(frame);

  EXPECT_EQ(frame.GetVoxel(6, 6, 4), 1u);
  EXPECT_EQ(frame.GetVoxel(1, 1, 4), 1u);
  EXPECT_EQ(frame.GetVoxel(3, 4, 7), 1u);
  EXPECT_EQ(frame.GetVoxel(4, 3, 0), 1u);
  EXPECT_EQ(frame.GetVoxel(6, 1, 5), 1u);
  EXPECT_EQ(frame.GetVoxel(1, 6, 2), 1u);
  EXPECT_EQ(frame.GetVoxel(7, 4, 4), 0u);
}

/*!
 * Test that a step short of both rounds, 511, it is not done yet.
 */
TEST(TurningWireframeTest, IsNotDoneBeforeTheLastStep) {
  TurningWireframe wireframe;

  StepBy(wireframe, (2u * kStepsPerRound) - 1u);

  EXPECT_FALSE(wireframe.IsDone());
}

/*!
 * Test that after both rounds, 512 steps, it is done.
 */
TEST(TurningWireframeTest, IsDoneAfterBothRounds) {
  TurningWireframe wireframe;

  StepBy(wireframe, 2u * kStepsPerRound);

  EXPECT_TRUE(wireframe.IsDone());
}

/*!
 * Test that once done it draws a dark frame, though it finds one lit.
 */
TEST(TurningWireframeTest, DrawsDarkWhenDone) {
  TurningWireframe wireframe;
  StepBy(wireframe, 2u * kStepsPerRound);
  Frame frame;
  frame.SetVoxels();

  wireframe.Draw(frame);

  EXPECT_EQ(CountLit(frame), 0u);
}

/*!
 * Test that a step after it is done leaves it done, rather than starting the
 * cube again.
 */
TEST(TurningWireframeTest, StaysDoneWhenSteppedOn) {
  TurningWireframe wireframe;
  StepBy(wireframe, 2u * kStepsPerRound);

  wireframe.Step();

  EXPECT_TRUE(wireframe.IsDone());
}

/*!
 * Test that a step takes 40 ms where it is made with no time of its own.
 */
TEST(TurningWireframeTest, StepsEach40Milliseconds) {
  TurningWireframe const effect{};

  EXPECT_EQ(effect.GetMillisecondsPerStep(), 40u);
}

/*!
 * Test that a step takes the time it is made with.
 */
TEST(TurningWireframeTest, StepsEachTimeItIsMadeWith) {
  TurningWireframe const effect{25u};

  EXPECT_EQ(effect.GetMillisecondsPerStep(), 25u);
}

}  // namespace
}  // namespace ledcube
