// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/effect/HilbertCurve.h"

#include <gtest/gtest.h>

#include "ledcube/Frame.h"
#include "ledcube/animation/Animation.h"
#include "test/support/frames.h"
#include "test/support/stepping.h"

namespace ledcube {
namespace {

/*!
 * Test that HilbertCurve has the members a Player calls, of the types
 * Animation.h names, as the compiler checks.
 */
TEST(HilbertCurveTest, MeetsTheContractOfAnAnimation) {
  static_assert(internal::IsAnimation<HilbertCurve>::kValue,
                "HilbertCurve is an animation a Player can play");
}

/*!
 * Test that it starts dark, lights 4 voxels after a step, and the cube after
 * 128.
 */
TEST(HilbertCurveTest, FillsTheCubeByFourVoxelsAStep) {
  HilbertCurve effect;
  Frame dark;
  Frame four;
  Frame full;

  effect.Draw(dark);
  effect.Step();
  effect.Draw(four);
  StepBy(effect, 127u);
  effect.Draw(full);

  EXPECT_EQ(CountLit(dark), 0u);
  EXPECT_EQ(CountLit(four), 4u);
  EXPECT_EQ(four.GetVoxel(0u, 0u, 0u), 1u);
  EXPECT_EQ(CountLit(full), 512u);
}

/*!
 * Test that a step later the voxel at 0, 0, 0 is dark and 508 are left, and
 * that it ends dark.
 */
TEST(HilbertCurveTest, DrawsItsStartInAfterThat) {
  HilbertCurve effect;
  Frame first;
  Frame end;

  StepBy(effect, 129u);
  effect.Draw(first);
  StepBy(effect, 127u);
  effect.Draw(end);

  EXPECT_EQ(CountLit(first), 508u);
  EXPECT_EQ(first.GetVoxel(0u, 0u, 0u), 0u);
  EXPECT_EQ(CountLit(end), 0u);
}

/*!
 * Test that it is done after 256 steps and not a step before, and stays as it
 * is then.
 */
TEST(HilbertCurveTest, IsDoneAfter256Steps) {
  HilbertCurve effect;
  StepBy(effect, 255u);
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
TEST(HilbertCurveTest, DarkensTheFrameFirst) {
  HilbertCurve effect;
  StepBy(effect, 5u);
  Frame dark;
  Frame lit;
  lit.SetVoxels();

  effect.Draw(dark);
  effect.Draw(lit);

  EXPECT_EQ(CountDiffering(dark, lit), 0u);
}

/*!
 * Test that a step takes 40 ms where it is made with no time of its own.
 */
TEST(HilbertCurveTest, StepsEach40Milliseconds) {
  HilbertCurve const effect;

  EXPECT_EQ(effect.GetMillisecondsPerStep(), 40u);
}

/*!
 * Test that a step takes the time it is made with.
 */
TEST(HilbertCurveTest, StepsEachTimeItIsMadeWith) {
  HilbertCurve const effect{25u};

  EXPECT_EQ(effect.GetMillisecondsPerStep(), 25u);
}

}  // namespace
}  // namespace ledcube
