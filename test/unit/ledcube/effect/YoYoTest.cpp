// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/effect/YoYo.h"

#include <gtest/gtest.h>
#include <stdint.h>

#include "ledcube/Frame.h"
#include "ledcube/animation/Animation.h"
#include "test/support/fixtures/unit/ledcube/effect/YoYoFixture.h"
#include "test/support/frames.h"
#include "test/support/stepping.h"

namespace ledcube {
namespace {

/*!
 * Test that YoYo has the members a Player calls, of the types Animation.h
 * names, as the compiler checks.
 */
TEST_F(YoYoTest, MeetsTheContractOfAnAnimation) {
  static_assert(internal::IsAnimation<YoYo>::value,
                "YoYo is an animation a Player can play");
}

/*!
 * Test that it runs down, sleeps and climbs back: its middle is in layer 5 at
 * the start, in layer 1 after 16 steps and until step 48, and in layer 5 again
 * after 64, where it rests until the next run after 72.
 */
TEST_F(YoYoTest, RunsDownItsString) {
  EXPECT_EQ(LayerOfTheYoYo(SeenAfter<YoYo>(0u)), 5u);
  EXPECT_EQ(LayerOfTheYoYo(SeenAfter<YoYo>(16u)), 1u);
  EXPECT_EQ(LayerOfTheYoYo(SeenAfter<YoYo>(48u)), 1u);
  EXPECT_EQ(LayerOfTheYoYo(SeenAfter<YoYo>(64u)), 5u);
  EXPECT_EQ(CountDiffering(SeenAfter<YoYo>(0u), SeenAfter<YoYo>(72u)), 0u);
}

/*!
 * Test that it gathers speed on its way down: after half the time, 8 steps, it
 * has come down by one of its four layers alone; and that it climbs slower and
 * slower: after half the time it is up by three of them, a layer below the
 * hand.
 */
TEST_F(YoYoTest, FallsFasterAndClimbsSlower) {
  EXPECT_EQ(LayerOfTheYoYo(SeenAfter<YoYo>(8u)), 4u);
  EXPECT_EQ(LayerOfTheYoYo(SeenAfter<YoYo>(56u)), 4u);
}

/*!
 * Test that the string joins it to the hand on each step.
 */
TEST_F(YoYoTest, HangsOnItsString) {
  YoYo effect;

  for (uint8_t step{0u}; step < 72u; step++) {
    Frame frame;
    effect.Draw(frame);
    for (uint8_t z{LayerOfTheYoYo(frame)}; z <= 7u; z++) {
      EXPECT_NE(frame.GetVoxel(4u, 4u, z), 0u) << "step " << int{step};
    }
    EXPECT_EQ(frame.GetVoxelsX(4u, 7u), 0x38u) << "step " << int{step};
    effect.Step();
  }
}

/*!
 * Test that both of its discs spin while it sleeps, an eighth of a turn each 2
 * steps, from a cross that stands upright to one that lies aslant, and that
 * they stand still in the hand.
 */
TEST_F(YoYoTest, SpinsWhileItSleeps) {
  Frame const upright{SeenAfter<YoYo>(20u)};
  Frame const aslant{SeenAfter<YoYo>(22u)};

  for (uint8_t y{2u}; y <= 6u; y = static_cast<uint8_t>(y + 4u)) {
    EXPECT_EQ(upright.GetVoxelsX(y, 0u), 0x10u) << "y " << int{y};
    EXPECT_EQ(upright.GetVoxelsX(y, 1u), 0x38u) << "y " << int{y};
    EXPECT_EQ(upright.GetVoxelsX(y, 2u), 0x10u) << "y " << int{y};
    EXPECT_EQ(aslant.GetVoxelsX(y, 0u), 0x28u) << "y " << int{y};
    EXPECT_EQ(aslant.GetVoxelsX(y, 1u), 0x10u) << "y " << int{y};
    EXPECT_EQ(aslant.GetVoxelsX(y, 2u), 0x28u) << "y " << int{y};
  }
  EXPECT_EQ(CountDiffering(SeenAfter<YoYo>(64u), SeenAfter<YoYo>(66u)), 0u);
}

/*!
 * Test that it is not done after 1000 steps: it runs on and on.
 */
TEST_F(YoYoTest, IsNeverDone) {
  YoYo effect;

  StepBy(effect, 1000u);

  EXPECT_FALSE(effect.IsDone());
}

/*!
 * Test that 18 steps in it draws the same on a frame with every voxel lit as on
 * a dark one.
 */
TEST_F(YoYoTest, DarkensWhatTheFrameHeld) {
  YoYo effect;
  StepBy(effect, 18u);
  Frame dark;
  Frame lit;
  lit.SetVoxels();

  effect.Draw(dark);
  effect.Draw(lit);

  EXPECT_NE(CountLit(dark), 0u);
  EXPECT_EQ(CountDiffering(dark, lit), 0u);
}

/*!
 * Test that a step takes 40 ms where it is made with no time of its own.
 */
TEST_F(YoYoTest, StepsEach40Milliseconds) {
  YoYo const effect;

  EXPECT_EQ(effect.GetMillisecondsPerStep(), 40u);
}

/*!
 * Test that a step takes the time it is made with.
 */
TEST_F(YoYoTest, StepsEachTimeItIsMadeWith) {
  YoYo const effect{25u};

  EXPECT_EQ(effect.GetMillisecondsPerStep(), 25u);
}

}  // namespace
}  // namespace ledcube
