// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/effect/WindingPlane.h"

#include <gtest/gtest.h>

#include "ledcube/Frame.h"
#include "ledcube/animation/Animation.h"
#include "test/support/frames.h"
#include "test/support/stepping.h"

namespace ledcube {
namespace {

/*!
 * Test that WindingPlane has the members a Player calls, of the types
 * Animation.h names, as the compiler checks.
 */
TEST(WindingPlaneTest, MeetsTheContractOfAnAnimation) {
  static_assert(internal::IsAnimation<WindingPlane>::kValue,
                "WindingPlane is an animation a Player can play");
}

/*!
 * Test that after 19 steps the bottom layer has turned past a quarter, layer 1,
 * 3 steps after it, stands at the quarter, and the top layer, which starts
 * after 21, has not turned.
 */
TEST(WindingPlaneTest, StartsItsLayersOneAfterAnother) {
  WindingPlane effect;
  StepBy(effect, 19u);
  Frame frame;

  effect.Draw(frame);

  EXPECT_NE(frame.GetVoxelsY(4u, 0u), 0xFFu);
  EXPECT_EQ(frame.GetVoxelsY(4u, 1u), 0xFFu);
  EXPECT_EQ(frame.GetVoxelsX(4u, 7u), 0xFFu);
}

/*!
 * Test that after 85 steps each layer has turned once and stands at the row at
 * y 4 again.
 */
TEST(WindingPlaneTest, StopsItsLayersWhereTheyStarted) {
  WindingPlane effect;
  StepBy(effect, 85u);
  Frame frame;

  effect.Draw(frame);

  EXPECT_EQ(LitLayers(frame), 0xFFu);
  EXPECT_EQ(CountRowsLit(frame, 4u), 8u);
}

/*!
 * Test that 8 steps into its way back, at step 99, the bottom layer is the
 * other diagonal than after 8 steps: turned an eighth to the other side.
 */
TEST(WindingPlaneTest, TurnsBackTheOtherWay) {
  WindingPlane effect;
  Frame there;
  Frame back;

  StepBy(effect, 8u);
  effect.Draw(there);
  StepBy(effect, 91u);
  effect.Draw(back);

  EXPECT_EQ(there.GetVoxel(6u, 6u, 0u), 1u);
  EXPECT_EQ(there.GetVoxel(6u, 1u, 0u), 0u);
  EXPECT_EQ(back.GetVoxel(6u, 1u, 0u), 1u);
  EXPECT_EQ(back.GetVoxel(6u, 6u, 0u), 0u);
}

/*!
 * Test that it is done after 182 steps and not a step before, and stays as it
 * is then.
 */
TEST(WindingPlaneTest, IsDoneAfter182Steps) {
  WindingPlane effect;
  StepBy(effect, 181u);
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
TEST(WindingPlaneTest, DarkensTheFrameFirst) {
  WindingPlane effect;
  StepBy(effect, 5u);
  Frame dark;
  Frame lit;
  lit.SetVoxels();

  effect.Draw(dark);
  effect.Draw(lit);

  EXPECT_EQ(CountDiffering(dark, lit), 0u);
}

/*!
 * Test that a step takes 30 ms where it is made with no time of its own.
 */
TEST(WindingPlaneTest, StepsEach30Milliseconds) {
  WindingPlane const effect;

  EXPECT_EQ(effect.GetMillisecondsPerStep(), 30u);
}

/*!
 * Test that a step takes the time it is made with.
 */
TEST(WindingPlaneTest, StepsEachTimeItIsMadeWith) {
  WindingPlane const effect{25u};

  EXPECT_EQ(effect.GetMillisecondsPerStep(), 25u);
}

}  // namespace
}  // namespace ledcube
