// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/effect/FoldingPlane.h"

#include <gtest/gtest.h>

#include "ledcube/Frame.h"
#include "ledcube/animation/Animation.h"
#include "test/support/frames.h"
#include "test/support/stepping.h"

namespace ledcube {
namespace {

/*!
 * Test that FoldingPlane has the members a Player calls, of the types
 * Animation.h names, as the compiler checks.
 */
TEST(FoldingPlaneTest, MeetsTheContractOfAnAnimation) {
  static_assert(internal::IsAnimation<FoldingPlane>::kValue,
                "FoldingPlane is an animation a Player can play");
}

/*!
 * Test that it starts on the face at y 0, 64 voxels.
 */
TEST(FoldingPlaneTest, StartsOnTheFaceAtYZero) {
  FoldingPlane const effect;
  Frame frame;

  effect.Draw(frame);

  EXPECT_EQ(frame.GetVoxelsX(0u, 5u), 0xFFu);
  EXPECT_EQ(CountLit(frame), 64u);
}

/*!
 * Test that it lies on the face at x 0 after a fold, 64 voxels.
 */
TEST(FoldingPlaneTest, FoldsOntoTheFaceAtXZero) {
  FoldingPlane effect;
  StepBy(effect, 8u);
  Frame frame;

  effect.Draw(frame);

  EXPECT_EQ(frame.GetVoxelsY(0u, 5u), 0xFFu);
  EXPECT_EQ(CountLit(frame), 64u);
}

/*!
 * Test that it lies on the face at y 7 after two folds, 64 voxels.
 */
TEST(FoldingPlaneTest, FoldsOntoTheFaceAtYSeven) {
  FoldingPlane effect;
  StepBy(effect, 16u);
  Frame frame;

  effect.Draw(frame);

  EXPECT_EQ(frame.GetVoxelsX(7u, 5u), 0xFFu);
  EXPECT_EQ(CountLit(frame), 64u);
}

/*!
 * Test that it lies on the face at x 7 after three folds, 64 voxels.
 */
TEST(FoldingPlaneTest, FoldsOntoTheFaceAtXSeven) {
  FoldingPlane effect;
  StepBy(effect, 24u);
  Frame frame;

  effect.Draw(frame);

  EXPECT_EQ(frame.GetVoxelsY(7u, 5u), 0xFFu);
  EXPECT_EQ(CountLit(frame), 64u);
}

/*!
 * Test that it is back on the face at y 0 at its end, 64 voxels.
 */
TEST(FoldingPlaneTest, EndsWhereItStarted) {
  FoldingPlane effect;
  StepBy(effect, 32u);
  Frame frame;

  effect.Draw(frame);

  EXPECT_EQ(frame.GetVoxelsX(0u, 5u), 0xFFu);
  EXPECT_EQ(CountLit(frame), 64u);
}

/*!
 * Test that half a fold on it runs from its hinge at 0, 0 to 5, 5.
 */
TEST(FoldingPlaneTest, StandsAslantWithinAFold) {
  FoldingPlane effect;
  StepBy(effect, 4u);
  Frame frame;

  effect.Draw(frame);

  EXPECT_EQ(frame.GetVoxel(0u, 0u, 0u), 1u);
  EXPECT_EQ(frame.GetVoxel(5u, 5u, 7u), 1u);
  EXPECT_EQ(CountLit(frame), 48u);
}

/*!
 * Test that it is done after 32 steps and not a step before, and stays as it
 * is then.
 */
TEST(FoldingPlaneTest, IsDoneAfter32Steps) {
  FoldingPlane effect;
  StepBy(effect, 31u);
  bool const done_before{effect.IsDone()};
  Frame end;
  Frame later;

  effect.Step();
  bool const done{effect.IsDone()};
  effect.Draw(end);
  StepBy(effect, 3u);
  effect.Draw(later);

  EXPECT_FALSE(done_before);
  EXPECT_TRUE(done);
  EXPECT_TRUE(effect.IsDone());
  EXPECT_EQ(CountDiffering(end, later), 0u);
}

/*!
 * Test that 5 steps in it draws the same on a frame with every voxel lit as on
 * a dark one.
 */
TEST(FoldingPlaneTest, DarkensTheFrameFirst) {
  FoldingPlane effect;
  StepBy(effect, 5u);
  Frame dark;
  Frame lit;
  lit.SetVoxels();

  effect.Draw(dark);
  effect.Draw(lit);

  EXPECT_EQ(CountDiffering(dark, lit), 0u);
}

/*!
 * Test that a step takes 60 ms where it is made with no time of its own.
 */
TEST(FoldingPlaneTest, StepsEach60Milliseconds) {
  FoldingPlane const effect;

  EXPECT_EQ(effect.GetMillisecondsPerStep(), 60u);
}

/*!
 * Test that a step takes the time it is made with.
 */
TEST(FoldingPlaneTest, StepsEachTimeItIsMadeWith) {
  FoldingPlane const effect{25u};

  EXPECT_EQ(effect.GetMillisecondsPerStep(), 25u);
}

}  // namespace
}  // namespace ledcube
