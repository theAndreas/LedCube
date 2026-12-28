// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/effect/BlackHole.h"

#include <gtest/gtest.h>
#include <stdint.h>

#include "ledcube/Frame.h"
#include "ledcube/animation/Animation.h"
#include "ledcube/graphics/transform.h"
#include "test/support/fixtures/unit/ledcube/effect/BlackHoleFixture.h"
#include "test/support/frames.h"
#include "test/support/stepping.h"

namespace ledcube {
namespace {

/*!
 * Test that BlackHole has the members a Player calls, of the types Animation.h
 * names, as the compiler checks.
 */
TEST_F(BlackHoleTest, MeetsTheContractOfAnAnimation) {
  static_assert(internal::IsAnimation<BlackHole>::value,
                "BlackHole is an animation a Player can play");
}

/*!
 * Test that a particle at the rim, 224, turns by 900 / 224 and falls in by 1,
 * and that one closer to the hole does both faster.
 */
TEST_F(BlackHoleTest, WhirlsFasterFurtherIn) {
  internal::Particle const outside{
      internal::Whirled(internal::Particle{250u, 224u})};
  internal::Particle const inside{
      internal::Whirled(internal::Particle{250u, 120u})};

  EXPECT_EQ(outside.angle, 254u);
  EXPECT_EQ(outside.distance, 223u);
  EXPECT_EQ(inside.angle, 1u);
  EXPECT_EQ(inside.distance, 117u);
}

/*!
 * Test that a particle that comes closer than the hole's edge, 96, is in the
 * jets, for four steps, and one at the edge is not yet.
 */
TEST_F(BlackHoleTest, ShootsOutWhatReachesTheHole) {
  EXPECT_EQ(internal::Whirled(internal::Particle{0u, 99u}).distance, 96u);
  EXPECT_EQ(internal::Whirled(internal::Particle{0u, 98u}).distance, 4u);
  EXPECT_EQ(internal::Whirled(internal::Particle{9u, 4u}).distance, 3u);
  EXPECT_EQ(internal::Whirled(internal::Particle{9u, 4u}).angle, 9u);
  EXPECT_EQ(internal::Whirled(internal::Particle{9u, 2u}).distance, 1u);
}

/*!
 * Test that after the last step in the jets another particle comes in at the
 * rim.
 */
TEST_F(BlackHoleTest, BringsAnotherInAtTheRim) {
  EXPECT_EQ(internal::Whirled(internal::Particle{9u, 1u}).distance, 224u);
}

/*!
 * Test that the cube is dark before the first step, which puts a disc about the
 * middle, no jet yet.
 */
TEST_F(BlackHoleTest, StartsWithADisc) {
  BlackHole effect;
  Frame before;
  before.SetVoxels();
  Frame first;

  effect.Draw(before);
  effect.Step();
  effect.Draw(first);

  EXPECT_EQ(CountLit(before), 0u);
  EXPECT_GE(CountLit(first), 15u);
  EXPECT_EQ(CountLit(MiddleOf(first)), 0u);
}

/*!
 * Test that in the middle the jets alone are seen, over 1000 steps: what goes
 * up goes down as well, so that the middle is the same upside down.
 */
TEST_F(BlackHoleTest, ShootsUpAndDownAlike) {
  BlackHole effect;

  for (uint16_t step{0u}; step < 1000u; step++) {
    effect.Step();
    Frame frame;
    effect.Draw(frame);
    Frame const middle{MiddleOf(frame)};
    Frame mirrored{middle};
    ASSERT_TRUE(Mirror(mirrored, Axis::kZ).IsOk());
    EXPECT_EQ(CountDiffering(middle, mirrored), 0u) << "step " << step;
  }
}

/*!
 * Test that over 1000 steps the jets reach the top and the bottom, the disc the
 * rim, and that it is never empty.
 */
TEST_F(BlackHoleTest, ReachesTheRimAndTheTop) {
  BlackHole effect;
  Frame everywhere;

  for (uint16_t step{0u}; step < 1000u; step++) {
    effect.Step();
    Frame frame;
    effect.Draw(frame);
    EXPECT_GE(CountLit(frame), 12u) << "step " << step;
    AddLit(everywhere, frame);
  }

  EXPECT_EQ(CountLitInLayer(everywhere, 0u), 4u);
  EXPECT_EQ(CountLitInLayer(everywhere, 7u), 4u);
  EXPECT_NE(CountLitAtX(everywhere, 0u), 0u);
  EXPECT_NE(CountLitAtY(everywhere, 7u), 0u);
}

/*!
 * Test that it is not done after 1000 steps: it runs on and on.
 */
TEST_F(BlackHoleTest, IsNeverDone) {
  BlackHole effect;

  StepBy(effect, 1000u);

  EXPECT_FALSE(effect.IsDone());
}

/*!
 * Test that 50 steps in it draws the same on a frame with every voxel lit as on
 * a dark one.
 */
TEST_F(BlackHoleTest, DarkensWhatTheFrameHeld) {
  BlackHole effect;
  StepBy(effect, 50u);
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
TEST_F(BlackHoleTest, StepsEach40Milliseconds) {
  BlackHole const effect;

  EXPECT_EQ(effect.GetMillisecondsPerStep(), 40u);
}

/*!
 * Test that a step takes the time it is made with.
 */
TEST_F(BlackHoleTest, StepsEachTimeItIsMadeWith) {
  BlackHole const effect{25u};

  EXPECT_EQ(effect.GetMillisecondsPerStep(), 25u);
}

}  // namespace
}  // namespace ledcube
