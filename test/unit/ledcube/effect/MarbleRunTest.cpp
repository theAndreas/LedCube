// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/effect/MarbleRun.h"

#include <gtest/gtest.h>
#include <stdint.h>

#include "ledcube/Frame.h"
#include "ledcube/animation/Animation.h"
#include "ledcube/graphics/point.h"
#include "test/support/frames.h"
#include "test/support/stepping.h"

namespace ledcube {
namespace {

/*!
 * Test that MarbleRun has the members a Player calls, of the types Animation.h
 * names, as the compiler checks.
 */
TEST(MarbleRunTest, MeetsTheContractOfAnAnimation) {
  static_assert(internal::IsAnimation<MarbleRun>::value,
                "MarbleRun is an animation a Player can play");
}

/*!
 * Test that a marble starts at the top above the corner of the front and the
 * right, and has come down a layer after eight voxels, round the corner of the
 * left.
 */
TEST(MarbleRunTest, RollsDownALayerEachEightVoxels) {
  Voxel const start{internal::MarbleAt(0u)};
  Voxel const before{internal::MarbleAt(7u)};
  Voxel const after{internal::MarbleAt(8u)};

  EXPECT_EQ(internal::PointOf(start), (internal::Point{{0u, 7u, 7u}}));
  EXPECT_EQ(internal::PointOf(before), (internal::Point{{0u, 0u, 7u}}));
  EXPECT_EQ(internal::PointOf(after), (internal::Point{{1u, 0u, 6u}}));
}

/*!
 * Test that a marble at the end of the track drops into the lift beside it, at
 * the bottom, and leaves it at the top, beside where the track starts.
 */
TEST(MarbleRunTest, LiftsAMarbleFromTheEndToTheTop) {
  Voxel const end{internal::MarbleAt(55u)};
  Voxel const lifted{internal::MarbleAt(56u)};
  Voxel const at_the_top{internal::MarbleAt(63u)};

  EXPECT_EQ(internal::PointOf(end), (internal::Point{{1u, 7u, 1u}}));
  EXPECT_EQ(internal::PointOf(lifted), (internal::Point{{1u, 6u, 0u}}));
  EXPECT_EQ(internal::PointOf(at_the_top), (internal::Point{{1u, 6u, 7u}}));
}

/*!
 * Test that it draws the track, 56 voxels from layer 6 to the bottom, eight in
 * each, and four marbles, one of them above the start of the track.
 */
TEST(MarbleRunTest, DrawsTheTrackAndFourMarbles) {
  MarbleRun const effect;
  Frame frame;

  effect.Draw(frame);

  EXPECT_EQ(CountLit(frame), 60u);
  EXPECT_EQ(frame.GetVoxel(0u, 7u, 7u), 1u);
  EXPECT_EQ(frame.GetVoxelsY(0u, 6u), 0xFFu);
  EXPECT_EQ(CountLitInLayer(frame, 7u), 1u);
}

/*!
 * Test that no marble ever hides in the track or another marble: at each of the
 * 64 steps of a round 60 voxels are lit.
 */
TEST(MarbleRunTest, ShowsEachMarbleAtEachStep) {
  MarbleRun effect;

  for (uint8_t step{0u}; step < 64u; step++) {
    Frame frame;
    effect.Draw(frame);
    EXPECT_EQ(CountLit(frame), 60u) << "step " << step;
    effect.Step();
  }
}

/*!
 * Test that after 16 steps each marble is where the one before it was, and that
 * a step before it is not.
 */
TEST(MarbleRunTest, RollsAMarbleToThePlaceOfTheNext) {
  MarbleRun effect;
  Frame start;
  Frame before;
  Frame after;

  effect.Draw(start);
  StepBy(effect, 15u);
  effect.Draw(before);
  effect.Step();
  effect.Draw(after);

  EXPECT_NE(CountDiffering(start, before), 0u);
  EXPECT_EQ(CountDiffering(start, after), 0u);
}

/*!
 * Test that it is not done after 1000 steps: it runs on and on.
 */
TEST(MarbleRunTest, IsNeverDone) {
  MarbleRun effect;

  StepBy(effect, 1000u);

  EXPECT_FALSE(effect.IsDone());
}

/*!
 * Test that 20 steps in it draws the same on a frame with every voxel lit as on
 * a dark one.
 */
TEST(MarbleRunTest, DarkensWhatTheFrameHeld) {
  MarbleRun effect;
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
 * Test that a step takes 60 ms where it is made with no time of its own.
 */
TEST(MarbleRunTest, StepsEach60Milliseconds) {
  MarbleRun const effect;

  EXPECT_EQ(effect.GetMillisecondsPerStep(), 60u);
}

/*!
 * Test that a step takes the time it is made with.
 */
TEST(MarbleRunTest, StepsEachTimeItIsMadeWith) {
  MarbleRun const effect{25u};

  EXPECT_EQ(effect.GetMillisecondsPerStep(), 25u);
}

}  // namespace
}  // namespace ledcube
