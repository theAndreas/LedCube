// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/effect/Spider.h"

#include <gtest/gtest.h>
#include <stdint.h>

#include "ledcube/Frame.h"
#include "ledcube/animation/Animation.h"
#include "test/support/fixtures/unit/ledcube/effect/SpiderFixture.h"
#include "test/support/frames.h"
#include "test/support/stepping.h"

namespace ledcube {
namespace {

/*!
 * Test that Spider has the members a Player calls, of the types Animation.h
 * names, as the compiler checks.
 */
TEST_F(SpiderTest, MeetsTheContractOfAnAnimation) {
  static_assert(internal::IsAnimation<Spider>::value,
                "Spider is an animation a Player can play");
}

/*!
 * Test that it hangs under the ceiling at the start, in the layers 5 and 6, is
 * down in the layers 2 and 3 after 20 steps, on the floor from step 40 to 64,
 * and up again from step 104 until its round ends.
 */
TEST_F(SpiderTest, LetsItselfDownAndClimbsUp) {
  // A column of its body, away from the thread, from the top bit 0 on.
  EXPECT_EQ(GlyphColumnAt(SeenAfter<Spider>(0u), 4u, 4u), 0x06u);
  EXPECT_EQ(GlyphColumnAt(SeenAfter<Spider>(20u), 4u, 4u), 0x30u);
  EXPECT_EQ(GlyphColumnAt(SeenAfter<Spider>(40u), 4u, 4u), 0xC0u);
  EXPECT_EQ(GlyphColumnAt(SeenAfter<Spider>(64u), 4u, 4u), 0xC0u);
  EXPECT_EQ(GlyphColumnAt(SeenAfter<Spider>(84u), 4u, 4u), 0x30u);
  EXPECT_EQ(GlyphColumnAt(SeenAfter<Spider>(104u), 4u, 4u), 0x06u);
  EXPECT_EQ(GlyphColumnAt(SeenAfter<Spider>(127u), 4u, 4u), 0x06u);
}

/*!
 * Test that on each step of a round it is whole: 2 x 2 x 2 voxels of a body on
 * a thread of one voxel a layer up to the ceiling, and beside them 12 voxels of
 * legs, one of each of the 4 knees and 8 feet.
 */
TEST_F(SpiderTest, HangsOnItsThreadWithEightLegs) {
  Spider effect;

  for (uint8_t step{0u}; step < 128u; step++) {
    Frame frame;
    effect.Draw(frame);
    uint8_t const body{LowestLayerOfTheBody(frame)};
    uint16_t const thread{static_cast<uint16_t>(6u - body)};
    EXPECT_EQ(CountLit(frame), 8u + thread + 12u) << "step " << int{step};
    for (uint8_t z{body}; z < kLedsPerSide; z++) {
      EXPECT_NE(frame.GetVoxel(3u, 3u, z), 0u) << "step " << int{step};
    }
    EXPECT_EQ(CountLegs(frame), 12u) << "step " << int{step};
    effect.Step();
  }
}

/*!
 * Test that its legs kick by turns on the way: at the corner by x 1 and y 1 the
 * foot along x is down at the start and up after 3 steps, that along y the
 * other way round, and at the next corner they do the opposite.
 */
TEST_F(SpiderTest, KicksItsLegsByTurns) {
  Frame const start{SeenAfter<Spider>(0u)};
  Frame const kicked{SeenAfter<Spider>(3u)};

  EXPECT_EQ(GlyphColumnAt(start, 1u, 2u), 0x04u);
  EXPECT_EQ(GlyphColumnAt(start, 2u, 1u), 0x02u);
  EXPECT_EQ(GlyphColumnAt(start, 6u, 2u), 0x02u);
  EXPECT_EQ(GlyphColumnAt(start, 5u, 1u), 0x04u);
  EXPECT_EQ(GlyphColumnAt(kicked, 1u, 2u), 0x02u);
  EXPECT_EQ(GlyphColumnAt(kicked, 2u, 1u), 0x04u);
  EXPECT_EQ(GlyphColumnAt(kicked, 6u, 2u), 0x04u);
  EXPECT_EQ(GlyphColumnAt(kicked, 5u, 1u), 0x02u);
}

/*!
 * Test that it is still while it waits, on the floor and under the ceiling, and
 * starts its round anew after 128 steps.
 */
TEST_F(SpiderTest, WaitsBelowAndAbove) {
  Frame const down{SeenAfter<Spider>(40u)};
  Frame const up{SeenAfter<Spider>(104u)};

  EXPECT_EQ(CountDiffering(down, SeenAfter<Spider>(43u)), 0u);
  EXPECT_EQ(CountDiffering(down, SeenAfter<Spider>(64u)), 0u);
  EXPECT_EQ(CountDiffering(up, SeenAfter<Spider>(107u)), 0u);
  EXPECT_EQ(CountDiffering(up, SeenAfter<Spider>(127u)), 0u);
  EXPECT_EQ(CountDiffering(up, SeenAfter<Spider>(128u)), 0u);
  EXPECT_NE(CountDiffering(up, SeenAfter<Spider>(148u)), 0u);
}

/*!
 * Test that it is not done after 1000 steps: it runs on and on.
 */
TEST_F(SpiderTest, IsNeverDone) {
  Spider effect;

  StepBy(effect, 1000u);

  EXPECT_FALSE(effect.IsDone());
}

/*!
 * Test that 20 steps in it draws the same on a frame with every voxel lit as on
 * a dark one.
 */
TEST_F(SpiderTest, DarkensWhatTheFrameHeld) {
  Spider effect;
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
TEST_F(SpiderTest, StepsEach60Milliseconds) {
  Spider const effect;

  EXPECT_EQ(effect.GetMillisecondsPerStep(), 60u);
}

/*!
 * Test that a step takes the time it is made with.
 */
TEST_F(SpiderTest, StepsEachTimeItIsMadeWith) {
  Spider const effect{25u};

  EXPECT_EQ(effect.GetMillisecondsPerStep(), 25u);
}

}  // namespace
}  // namespace ledcube
