// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/effect/Saturn.h"

#include <gtest/gtest.h>
#include <stdint.h>

#include "ledcube/Frame.h"
#include "ledcube/animation/Animation.h"
#include "test/support/fixtures/unit/ledcube/effect/SaturnFixture.h"
#include "test/support/frames.h"
#include "test/support/stepping.h"

namespace ledcube {
namespace {

/*!
 * Test that Saturn has the members a Player calls, of the types Animation.h
 * names, as the compiler checks.
 */
TEST_F(SaturnTest, MeetsTheContractOfAnAnimation) {
  static_assert(internal::IsAnimation<Saturn>::value,
                "Saturn is an animation a Player can play");
}

/*!
 * Test that on each step of a round the planet stands whole, 56 voxels up to a
 * squared distance of 19 half voxels, and a gap parts it from the ring, those
 * at 27.
 */
TEST_F(SaturnTest, HasAPlanetWithAGapAroundIt) {
  Saturn effect;

  for (uint8_t step{0u}; step < 128u; step++) {
    Frame frame;
    effect.Draw(frame);
    EXPECT_EQ(CountLitInShell(frame, Shell{0u, 19u}), 56u) << int{step};
    EXPECT_EQ(CountLitInShell(frame, Shell{27u, 27u}), 0u) << int{step};
    EXPECT_GE(CountLitInShell(frame, Shell{35u, 59u}), 24u) << int{step};
    EXPECT_LE(CountLitInShell(frame, Shell{35u, 59u}), 48u) << int{step};
    EXPECT_EQ(CountLitInShell(frame, Shell{67u, 147u}), 0u) << int{step};
    effect.Step();
  }
}

/*!
 * Test that the ring is tilted, high at x 0 and low at x 7 at the start, and
 * that its high side goes round: to y 0 after 32 steps, to x 7 after 64 and to
 * y 7 after 96.
 */
TEST_F(SaturnTest, WobblesItsRingRound) {
  Frame const start{SeenAfter<Saturn>(0u)};
  Frame const quarter{SeenAfter<Saturn>(32u)};
  Frame const half{SeenAfter<Saturn>(64u)};
  Frame const three_quarters{SeenAfter<Saturn>(96u)};

  // The layers 5 and 2, from the top bit 0 on.
  EXPECT_EQ(GlyphColumnAt(start, 0u, 3u), 0x04u);
  EXPECT_EQ(GlyphColumnAt(start, 7u, 3u), 0x20u);
  EXPECT_EQ(GlyphColumnAt(quarter, 3u, 0u), 0x04u);
  EXPECT_EQ(GlyphColumnAt(quarter, 3u, 7u), 0x20u);
  EXPECT_EQ(GlyphColumnAt(half, 0u, 3u), 0x20u);
  EXPECT_EQ(GlyphColumnAt(half, 7u, 3u), 0x04u);
  EXPECT_EQ(GlyphColumnAt(three_quarters, 3u, 0u), 0x20u);
  EXPECT_EQ(GlyphColumnAt(three_quarters, 3u, 7u), 0x04u);
}

/*!
 * Test that it shows its start again after a round of 128 steps.
 */
TEST_F(SaturnTest, StartsAnewAfterARound) {
  Frame const start{SeenAfter<Saturn>(0u)};

  EXPECT_EQ(CountDiffering(start, SeenAfter<Saturn>(128u)), 0u);
}

/*!
 * Test that it is not done after 1000 steps: it runs on and on.
 */
TEST_F(SaturnTest, IsNeverDone) {
  Saturn effect;

  StepBy(effect, 1000u);

  EXPECT_FALSE(effect.IsDone());
}

/*!
 * Test that 30 steps in it draws the same on a frame with every voxel lit as on
 * a dark one.
 */
TEST_F(SaturnTest, DarkensWhatTheFrameHeld) {
  Saturn effect;
  StepBy(effect, 30u);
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
TEST_F(SaturnTest, StepsEach40Milliseconds) {
  Saturn const effect;

  EXPECT_EQ(effect.GetMillisecondsPerStep(), 40u);
}

/*!
 * Test that a step takes the time it is made with.
 */
TEST_F(SaturnTest, StepsEachTimeItIsMadeWith) {
  Saturn const effect{25u};

  EXPECT_EQ(effect.GetMillisecondsPerStep(), 25u);
}

}  // namespace
}  // namespace ledcube
