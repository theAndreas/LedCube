// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/effect/DoublePendulum.h"

#include <gtest/gtest.h>
#include <stdint.h>

#include "ledcube/Frame.h"
#include "ledcube/animation/Animation.h"
#include "test/support/fixtures/unit/ledcube/effect/DoublePendulumFixture.h"
#include "test/support/frames.h"
#include "test/support/stepping.h"

namespace ledcube {
namespace {

/*!
 * Test that DoublePendulum has the members a Player calls, of the types
 * Animation.h names, as the compiler checks.
 */
TEST_F(DoublePendulumTest, MeetsTheContractOfAnAnimation) {
  static_assert(internal::IsAnimation<DoublePendulum>::value,
                "DoublePendulum is an animation a Player can play");
}

/*!
 * Test that the energy is that of the heights of the arms at rest: hanging,
 * flat and upright, 300 for the lower arm and 600 for the upper one, which
 * carries the lower.
 */
TEST_F(DoublePendulumTest, HasTheEnergyOfItsHeight) {
  EXPECT_EQ(internal::EnergyOf(HeldAt(0u, 0u)), -900);
  EXPECT_EQ(internal::EnergyOf(HeldAt(64u, 64u)), 0);
  EXPECT_EQ(internal::EnergyOf(HeldAt(64u, 128u)), 300);
  EXPECT_EQ(internal::EnergyOf(HeldAt(128u, 128u)), 900);
}

/*!
 * Test that an arm that turns adds the energy of its speed, and that two that
 * turn alike add more than each alone, as the upper one carries the lower.
 */
TEST_F(DoublePendulumTest, HasTheEnergyOfItsSpeed) {
  internal::Pendulum lower{HeldAt(64u, 64u)};
  internal::Pendulum both{HeldAt(64u, 64u)};

  lower.lower.speed = 16000;
  both.upper.speed = 16000;
  both.lower.speed = 16000;

  // 16000 * 16000 / 166880 is 1534.
  EXPECT_EQ(internal::EnergyOf(lower), 767);
  EXPECT_EQ(internal::EnergyOf(both), 3835);
}

/*!
 * Test that gravity pulls an arm that lies to the right down, and one that lies
 * to the left as well, each the other way round.
 */
TEST_F(DoublePendulumTest, FallsToTheSideItLiesOn) {
  internal::Pendulum const right{internal::Swung(HeldAt(64u, 64u))};
  internal::Pendulum const left{internal::Swung(HeldAt(192u, 192u))};

  EXPECT_LT(right.upper.speed, 0);
  EXPECT_LT(right.upper.angle, 64u * 256u);
  EXPECT_GT(left.upper.speed, 0);
  EXPECT_GT(left.upper.angle, 192u * 256u);
}

/*!
 * Test that it neither comes to rest nor runs away: from 200 steps on, 20000
 * steps, 10 min, keep the energy between 400 and 1000, about the 750 it is held
 * at.
 */
TEST_F(DoublePendulumTest, HoldsItsEnergy) {
  internal::Pendulum pendulum{HeldAt(90u, 128u)};
  SwingBy(pendulum, 200u);

  EnergyRange const energy{EnergyOver(pendulum, 20000u)};

  EXPECT_GE(energy.least, 400);
  EXPECT_LE(energy.most, 1000);
}

/*!
 * Test that the speed of an arm stays within its 16 bits where a push would
 * bring it beyond.
 */
TEST_F(DoublePendulumTest, KeepsItsSpeedWithinBounds) {
  internal::Pendulum pendulum{HeldAt(64u, 192u)};
  pendulum.upper.speed = 32767;
  pendulum.lower.speed = -32767;

  EnergyRange const energy{EnergyOver(pendulum, 500u)};

  EXPECT_GT(energy.least, -900);
  EXPECT_LT(energy.most, 20000);
}

/*!
 * Test that it starts by hanging down in the middle, from the voxel in the
 * center to the bottom layer, with no trail.
 */
TEST_F(DoublePendulumTest, HangsFromTheMiddleAtFirst) {
  DoublePendulum const effect;
  Frame frame;

  effect.Draw(frame);

  EXPECT_EQ(CountLit(frame), 5u);
  EXPECT_EQ(frame.GetVoxelsZ(4u, 4u), 0x1Fu);
}

/*!
 * Test that both arms and the trail are seen: over 1000 steps the center, where
 * it hangs, is always lit, and at most the 24 voxels of the trail and the 10 of
 * the arms are.
 */
TEST_F(DoublePendulumTest, ShowsItsArmsAndItsTrail) {
  DoublePendulum effect;

  for (uint16_t step{0u}; step < 1000u; step++) {
    effect.Step();
    Frame frame;
    effect.Draw(frame);
    EXPECT_EQ(frame.GetVoxel(4u, 4u, 4u), 1u) << "step " << step;
    EXPECT_LE(CountLit(frame), 34u) << "step " << step;
  }
}

/*!
 * Test that the tip reaches the faces: over 3000 steps, 90 s, in which its
 * plane turns almost three times, each of the six is lit.
 */
TEST_F(DoublePendulumTest, ReachesTheFaces) {
  DoublePendulum effect;
  Frame seen;

  for (uint16_t step{0u}; step < 3000u; step++) {
    effect.Step();
    Frame frame;
    effect.Draw(frame);
    AddLit(seen, frame);
  }

  EXPECT_NE(CountLitAtX(seen, 0u), 0u);
  EXPECT_NE(CountLitAtX(seen, 7u), 0u);
  EXPECT_NE(CountLitAtY(seen, 0u), 0u);
  EXPECT_NE(CountLitAtY(seen, 7u), 0u);
  EXPECT_NE(CountLitInLayer(seen, 0u), 0u);
  EXPECT_NE(CountLitInLayer(seen, 7u), 0u);
}

/*!
 * Test that chance decides where it starts: two in a row are not alike 100
 * steps later.
 */
TEST_F(DoublePendulumTest, StartsByChance) {
  DoublePendulum first;
  DoublePendulum second;
  Frame first_frame;
  Frame second_frame;

  StepBy(first, 100u);
  StepBy(second, 100u);
  first.Draw(first_frame);
  second.Draw(second_frame);

  EXPECT_NE(CountDiffering(first_frame, second_frame), 0u);
}

/*!
 * Test that it never starts in balance, both arms straight up, where nothing
 * would move it: from each of 1000 seeds, among them 102, whose upper arm
 * starts upright, it has moved on after 200 steps.
 */
TEST_F(DoublePendulumTest, MovesFromWhereverItStarts) {
  EXPECT_EQ(CountStandingStill(1000u), 0u);
}

/*!
 * Test that it is not done after 1000 steps: it runs on and on.
 */
TEST_F(DoublePendulumTest, IsNeverDone) {
  DoublePendulum effect;

  StepBy(effect, 1000u);

  EXPECT_FALSE(effect.IsDone());
}

/*!
 * Test that 50 steps in it draws the same on a frame with every voxel lit as on
 * a dark one.
 */
TEST_F(DoublePendulumTest, DarkensWhatTheFrameHeld) {
  DoublePendulum effect;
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
 * Test that a step takes 30 ms where it is made with no time of its own.
 */
TEST_F(DoublePendulumTest, StepsEach30Milliseconds) {
  DoublePendulum const effect;

  EXPECT_EQ(effect.GetMillisecondsPerStep(), 30u);
}

/*!
 * Test that a step takes the time it is made with.
 */
TEST_F(DoublePendulumTest, StepsEachTimeItIsMadeWith) {
  DoublePendulum const effect{25u};

  EXPECT_EQ(effect.GetMillisecondsPerStep(), 25u);
}

}  // namespace
}  // namespace ledcube
