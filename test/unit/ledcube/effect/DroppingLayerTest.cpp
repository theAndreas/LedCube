// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/effect/DroppingLayer.h"

#include <gtest/gtest.h>

#include "ledcube/Frame.h"
#include "ledcube/animation/Animation.h"
#include "test/support/frames.h"
#include "test/support/stepping.h"

namespace ledcube {
namespace {

/*!
 * Test that DroppingLayer has the members a Player calls, of the types
 * Animation.h names, as the compiler checks.
 */
TEST(DroppingLayerTest, MeetsTheContractOfAnAnimation) {
  static_assert(internal::IsAnimation<DroppingLayer>::kValue,
                "DroppingLayer is an animation a Player can play");
}

/*!
 * Test that it is the top layer before a step and at its end.
 */
TEST(DroppingLayerTest, StartsAndEndsAsTheTopLayer) {
  DroppingLayer effect;
  Frame start;
  Frame end;

  effect.Draw(start);
  StepBy(effect, 42u);
  effect.Draw(end);

  EXPECT_EQ(LitLayers(start), 0x80u);
  EXPECT_EQ(CountLit(start), 64u);
  EXPECT_EQ(LitLayers(end), 0x80u);
  EXPECT_EQ(CountLit(end), 64u);
}

/*!
 * Test that after 4 steps the row at y 0 is 4 layers down, that at y 1 is 2,
 * and that at y 2 is about to fall.
 */
TEST(DroppingLayerTest, DropsRowByRow) {
  DroppingLayer effect;
  StepBy(effect, 4u);
  Frame frame;

  effect.Draw(frame);

  EXPECT_EQ(frame.GetVoxelsX(0u, 3u), 0xFFu);
  EXPECT_EQ(frame.GetVoxelsX(1u, 5u), 0xFFu);
  EXPECT_EQ(frame.GetVoxelsX(2u, 7u), 0xFFu);
}

/*!
 * Test that it lies in the bottom layer from step 21 to step 25.
 */
TEST(DroppingLayerTest, RestsAtTheBottom) {
  DroppingLayer effect;
  Frame landed;
  Frame rested;

  StepBy(effect, 21u);
  effect.Draw(landed);
  StepBy(effect, 4u);
  effect.Draw(rested);

  EXPECT_EQ(LitLayers(landed), 0x01u);
  EXPECT_EQ(LitLayers(rested), 0x01u);
}

/*!
 * Test that 4 steps into its way up, at step 29, the columns about the axis are
 * 4 layers up, the next ring 2, and the outer ones at the bottom.
 */
TEST(DroppingLayerTest, RisesFromTheMiddleOutward) {
  DroppingLayer effect;
  StepBy(effect, 29u);
  Frame frame;

  effect.Draw(frame);

  EXPECT_EQ(frame.GetVoxel(3u, 4u, 4u), 1u);
  EXPECT_EQ(frame.GetVoxel(2u, 4u, 2u), 1u);
  EXPECT_EQ(frame.GetVoxel(1u, 4u, 0u), 1u);
  EXPECT_EQ(frame.GetVoxel(0u, 4u, 0u), 1u);
}

/*!
 * Test that it is done after 42 steps and not a step before, and stays as it
 * is then.
 */
TEST(DroppingLayerTest, IsDoneAfter42Steps) {
  DroppingLayer effect;
  StepBy(effect, 41u);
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
TEST(DroppingLayerTest, DarkensTheFrameFirst) {
  DroppingLayer effect;
  StepBy(effect, 5u);
  Frame dark;
  Frame lit;
  lit.SetVoxels();

  effect.Draw(dark);
  effect.Draw(lit);

  EXPECT_EQ(CountDiffering(dark, lit), 0u);
}

/*!
 * Test that a step takes 50 ms where it is made with no time of its own.
 */
TEST(DroppingLayerTest, StepsEach50Milliseconds) {
  DroppingLayer const effect;

  EXPECT_EQ(effect.GetMillisecondsPerStep(), 50u);
}

/*!
 * Test that a step takes the time it is made with.
 */
TEST(DroppingLayerTest, StepsEachTimeItIsMadeWith) {
  DroppingLayer const effect{25u};

  EXPECT_EQ(effect.GetMillisecondsPerStep(), 25u);
}

}  // namespace
}  // namespace ledcube
