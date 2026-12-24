// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/effect/RisingPyramid.h"

#include <gtest/gtest.h>

#include "ledcube/Frame.h"
#include "ledcube/animation/Animation.h"
#include "test/support/frames.h"
#include "test/support/stepping.h"

namespace ledcube {
namespace {

/*!
 * Test that RisingPyramid has the members a Player calls, of the types
 * Animation.h names, as the compiler checks.
 */
TEST(RisingPyramidTest, MeetsTheContractOfAnAnimation) {
  static_assert(internal::IsAnimation<RisingPyramid>::kValue,
                "RisingPyramid is an animation a Player can play");
}

/*!
 * Test that it starts as the bottom layer, on a frame it darkens.
 */
TEST(RisingPyramidTest, StartsAsTheBottomLayer) {
  RisingPyramid const effect;
  Frame frame;
  frame.SetVoxels();

  effect.Draw(frame);

  EXPECT_EQ(LitLayers(frame), 0x01u);
  EXPECT_EQ(CountLit(frame), 64u);
}

/*!
 * Test that after 6 steps its rings of 28, 20, 12 and 4 columns stand 1, 3, 5
 * and 7 voxels high, 176 voxels.
 */
TEST(RisingPyramidTest, StandsInStepsAtItsFullHeight) {
  RisingPyramid effect;
  StepBy(effect, 6u);
  Frame frame;

  effect.Draw(frame);

  EXPECT_EQ(frame.GetVoxelsZ(0u, 3u), 0x01u);
  EXPECT_EQ(frame.GetVoxelsZ(1u, 6u), 0x07u);
  EXPECT_EQ(frame.GetVoxelsZ(5u, 2u), 0x1Fu);
  EXPECT_EQ(frame.GetVoxelsZ(4u, 3u), 0x7Fu);
  EXPECT_EQ(CountLit(frame), 176u);
}

/*!
 * Test that after a step all but the outer ring stand 2 voxels high.
 */
TEST(RisingPyramidTest, PushesUpFlatAtFirst) {
  RisingPyramid effect;
  StepBy(effect, 1u);
  Frame frame;

  effect.Draw(frame);

  EXPECT_EQ(LitLayers(frame), 0x03u);
  EXPECT_EQ(CountLit(frame), 100u);
}

/*!
 * Test that it is done after 12 steps and not a step before, and stays as it
 * is then.
 */
TEST(RisingPyramidTest, IsDoneAfter12Steps) {
  RisingPyramid effect;
  StepBy(effect, 11u);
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
 * Test that a step takes 100 ms where it is made with no time of its own.
 */
TEST(RisingPyramidTest, StepsEach100Milliseconds) {
  RisingPyramid const effect;

  EXPECT_EQ(effect.GetMillisecondsPerStep(), 100u);
}

/*!
 * Test that a step takes the time it is made with.
 */
TEST(RisingPyramidTest, StepsEachTimeItIsMadeWith) {
  RisingPyramid const effect{25u};

  EXPECT_EQ(effect.GetMillisecondsPerStep(), 25u);
}

}  // namespace
}  // namespace ledcube
