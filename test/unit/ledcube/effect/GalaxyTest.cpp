// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/effect/Galaxy.h"

#include <gtest/gtest.h>
#include <stdint.h>

#include "ledcube/Frame.h"
#include "ledcube/animation/Animation.h"
#include "test/support/fixtures/unit/ledcube/effect/GalaxyFixture.h"
#include "test/support/frames.h"
#include "test/support/stepping.h"

namespace ledcube {
namespace {

/*!
 * Test that Galaxy has the members a Player calls, of the types Animation.h
 * names, as the compiler checks.
 */
TEST(GalaxyTest, MeetsTheContractOfAnAnimation) {
  static_assert(internal::IsAnimation<Galaxy>::value,
                "Galaxy is an animation a Player can play");
}

/*!
 * Test that the core, the eight voxels in the middle, is lit at each of 1024
 * steps, a whole round of the lean.
 */
TEST(GalaxyTest, KeepsItsCoreLit) {
  Galaxy effect;
  uint16_t dark{0u};

  for (uint16_t step{0u}; step < 1024u; step++) {
    Frame frame;
    effect.Draw(frame);
    dark = static_cast<uint16_t>(dark + (8u - CountLitInTheCore(frame)));
    effect.Step();
  }

  EXPECT_EQ(dark, 0u);
}

/*!
 * Test that its two arms lie opposite each other: a column off the core is lit
 * where the one turned by half a turn is, but for the rounding of a few.
 */
TEST(GalaxyTest, HasTwoArmsOppositeEachOther) {
  Galaxy const effect;
  Frame frame;

  effect.Draw(frame);

  EXPECT_LE(CountColumnsWithoutTheirOpposite(frame), 4u);
  EXPECT_GE(CountColumnsLighting(frame, 1u, 8u), 16u);
  EXPECT_LE(CountColumnsLighting(frame, 1u, 8u), 30u);
}

/*!
 * Test that the arms reach the faces: over a turn, each of the four sides is
 * lit.
 */
TEST(GalaxyTest, ReachesTheFaces) {
  Galaxy effect;
  Frame seen;

  for (uint8_t step{0u}; step < 86u; step++) {
    Frame frame;
    effect.Draw(frame);
    AddLit(seen, frame);
    effect.Step();
  }

  EXPECT_NE(CountLitAtX(seen, 0u), 0u);
  EXPECT_NE(CountLitAtX(seen, 7u), 0u);
  EXPECT_NE(CountLitAtY(seen, 0u), 0u);
  EXPECT_NE(CountLitAtY(seen, 7u), 0u);
}

/*!
 * Test that it leans: it lights layers above and below its core, and none of
 * the top and the bottom one.
 */
TEST(GalaxyTest, Leans) {
  Galaxy const effect;
  Frame frame;

  effect.Draw(frame);

  EXPECT_NE(CountLitInLayer(frame, 2u), 0u);
  EXPECT_NE(CountLitInLayer(frame, 5u), 0u);
  EXPECT_EQ(CountLitInLayer(frame, 0u), 0u);
  EXPECT_EQ(CountLitInLayer(frame, 7u), 0u);
}

/*!
 * Test that it goes on without a jump: after a whole round of the lean, 1024
 * steps, it is as at the start.
 */
TEST(GalaxyTest, StartsOverWithoutAJump) {
  Galaxy const start;
  Galaxy wrapped;
  Frame first;
  Frame again;

  start.Draw(first);
  StepBy(wrapped, 1024u);
  wrapped.Draw(again);

  EXPECT_EQ(CountDiffering(first, again), 0u);
}

/*!
 * Test that it is not done after 1000 steps: it runs on and on.
 */
TEST(GalaxyTest, IsNeverDone) {
  Galaxy effect;

  StepBy(effect, 1000u);

  EXPECT_FALSE(effect.IsDone());
}

/*!
 * Test that 20 steps in it draws the same on a frame with every voxel lit as on
 * a dark one.
 */
TEST(GalaxyTest, DarkensWhatTheFrameHeld) {
  Galaxy effect;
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
 * Test that a step takes 40 ms where it is made with no time of its own.
 */
TEST(GalaxyTest, StepsEach40Milliseconds) {
  Galaxy const effect;

  EXPECT_EQ(effect.GetMillisecondsPerStep(), 40u);
}

/*!
 * Test that a step takes the time it is made with.
 */
TEST(GalaxyTest, StepsEachTimeItIsMadeWith) {
  Galaxy const effect{25u};

  EXPECT_EQ(effect.GetMillisecondsPerStep(), 25u);
}

}  // namespace
}  // namespace ledcube
