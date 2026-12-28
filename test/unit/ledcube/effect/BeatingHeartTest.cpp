// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/effect/BeatingHeart.h"

#include <gtest/gtest.h>
#include <stdint.h>

#include "ledcube/Frame.h"
#include "ledcube/animation/Animation.h"
#include "test/support/fixtures/unit/ledcube/effect/BeatingHeartFixture.h"
#include "test/support/frames.h"
#include "test/support/stepping.h"

namespace ledcube {
namespace {

/*!
 * Test that BeatingHeart has the members a Player calls, of the types
 * Animation.h names, as the compiler checks.
 */
TEST(BeatingHeartTest, MeetsTheContractOfAnAnimation) {
  static_assert(internal::IsAnimation<BeatingHeart>::value,
                "BeatingHeart is an animation a Player can play");
}

/*!
 * Test that the heart is large at the two beats of a double beat, two steps
 * each, and small in the rest of its 16 steps.
 */
TEST(BeatingHeartTest, BeatsTwiceInADoubleBeat) {
  EXPECT_EQ(LargeStepsOfADoubleBeat(), 0x0033u);
}

/*!
 * Test that it starts as a large heart that looks to the front: two lobes,
 * eight voxels wide below them, and a point at the bottom.
 */
TEST(BeatingHeartTest, ShowsAHeartToTheFront) {
  BeatingHeart const effect;
  Frame frame;

  effect.Draw(frame);

  EXPECT_EQ(SeenFromTheFront(frame),
            (FacePicture{{".##..##.", "########", "########", "########",
                          ".######.", "..####..", "...##...", "........"}}));
}

/*!
 * Test that it is four voxels thick, and thinner at its lobes and its point.
 */
TEST(BeatingHeartTest, IsFourVoxelsThick) {
  BeatingHeart const effect;
  Frame frame;

  effect.Draw(frame);

  EXPECT_EQ(LitPlanesAlongX(frame), 0x3Cu);
  EXPECT_EQ(CountLitInLayer(frame, 5u), 32u);
  EXPECT_EQ(CountLitInLayer(frame, 7u), 8u);
  EXPECT_EQ(CountLitInLayer(frame, 1u), 4u);
}

/*!
 * Test that the small heart has the shape of the large one: after eight double
 * beats, half a turn, and two steps it is six voxels wide, a layer lower at the
 * top and higher at the bottom.
 */
TEST(BeatingHeartTest, ShrinksBetweenTheBeats) {
  BeatingHeart effect;
  Frame frame;

  StepBy(effect, 2u);
  effect.Draw(frame);

  EXPECT_EQ(LitLayers(frame), 0x7Cu);
  EXPECT_EQ(CountLitAtY(frame, 0u), 0u);
  EXPECT_EQ(CountLitAtY(frame, 7u), 0u);
}

/*!
 * Test that it turns about the axis: after two double beats, 32 steps, a
 * quarter of a turn on, it is as wide along x as it was along y, and after 128
 * steps as at the start.
 */
TEST(BeatingHeartTest, TurnsAboutTheAxis) {
  BeatingHeart effect;
  Frame start;
  Frame quarter;
  Frame round;

  effect.Draw(start);
  StepBy(effect, 32u);
  effect.Draw(quarter);
  StepBy(effect, 96u);
  effect.Draw(round);

  EXPECT_EQ(LitPlanesAlongX(quarter), 0xFFu);
  EXPECT_EQ(CountLitAtY(quarter, 1u), 0u);
  EXPECT_EQ(CountLitAtY(quarter, 6u), 0u);
  EXPECT_EQ(CountLit(quarter), CountLit(start));
  EXPECT_EQ(CountDiffering(start, round), 0u);
}

/*!
 * Test that it is not done after 1000 steps: it runs on and on.
 */
TEST(BeatingHeartTest, IsNeverDone) {
  BeatingHeart effect;

  StepBy(effect, 1000u);

  EXPECT_FALSE(effect.IsDone());
}

/*!
 * Test that 20 steps in it draws the same on a frame with every voxel lit as on
 * a dark one.
 */
TEST(BeatingHeartTest, DarkensWhatTheFrameHeld) {
  BeatingHeart effect;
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
TEST(BeatingHeartTest, StepsEach60Milliseconds) {
  BeatingHeart const effect;

  EXPECT_EQ(effect.GetMillisecondsPerStep(), 60u);
}

/*!
 * Test that a step takes the time it is made with.
 */
TEST(BeatingHeartTest, StepsEachTimeItIsMadeWith) {
  BeatingHeart const effect{25u};

  EXPECT_EQ(effect.GetMillisecondsPerStep(), 25u);
}

}  // namespace
}  // namespace ledcube
