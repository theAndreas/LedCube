// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/effect/Pumpjack.h"

#include <gtest/gtest.h>
#include <stdint.h>

#include "ledcube/Frame.h"
#include "ledcube/animation/Animation.h"
#include "test/support/fixtures/unit/ledcube/effect/PumpjackFixture.h"
#include "test/support/frames.h"
#include "test/support/stepping.h"

namespace ledcube {
namespace {

/*!
 * Test that Pumpjack has the members a Player calls, of the types Animation.h
 * names, as the compiler checks.
 */
TEST_F(PumpjackTest, MeetsTheContractOfAnAnimation) {
  static_assert(internal::IsAnimation<Pumpjack>::value,
                "Pumpjack is an animation a Player can play");
}

/*!
 * Test that the beam nods: at the start it lies level in layer 5, after 16
 * steps its head at x 0 is down in layer 3 and its other end up in layer 7,
 * after 32 it is level again, and after 48 it is the other way round.
 */
TEST_F(PumpjackTest, NodsItsBeam) {
  EXPECT_EQ(HighestLayerAtX(SeenAfter<Pumpjack>(0u), 0u), 5u);
  EXPECT_EQ(HighestLayerAtX(SeenAfter<Pumpjack>(0u), 7u), 5u);
  EXPECT_EQ(HighestLayerAtX(SeenAfter<Pumpjack>(16u), 0u), 3u);
  EXPECT_EQ(HighestLayerAtX(SeenAfter<Pumpjack>(16u), 7u), 7u);
  EXPECT_EQ(HighestLayerAtX(SeenAfter<Pumpjack>(32u), 0u), 5u);
  EXPECT_EQ(HighestLayerAtX(SeenAfter<Pumpjack>(32u), 7u), 5u);
  EXPECT_EQ(HighestLayerAtX(SeenAfter<Pumpjack>(48u), 0u), 7u);
  EXPECT_EQ(HighestLayerAtX(SeenAfter<Pumpjack>(48u), 7u), 3u);
}

/*!
 * Test that on each step of a nod the beam reaches across the cube in both
 * rows, the rod joins its head to the ground, and a weight of a voxel in each
 * row hangs below its other end.
 */
TEST_F(PumpjackTest, JoinsItsHeadToTheGround) {
  Pumpjack effect;

  for (uint8_t step{0u}; step < 64u; step++) {
    Frame frame;
    effect.Draw(frame);
    uint8_t const head{HighestLayerAtX(frame, 0u)};
    for (uint8_t z{0u}; z <= head; z++) {
      EXPECT_NE(frame.GetVoxel(0u, 3u, z), 0u) << "step " << int{step};
    }
    EXPECT_EQ(CountLitAtX(frame, 0u), head + 1u + 2u) << "step " << int{step};
    EXPECT_EQ(CountLitAtX(frame, 7u), 4u) << "step " << int{step};
    for (uint8_t x{0u}; x < kLedsPerSide; x++) {
      EXPECT_NE(GlyphColumnAt(frame, x, 3u), 0u) << "step " << int{step};
      EXPECT_NE(GlyphColumnAt(frame, x, 4u), 0u) << "step " << int{step};
    }
    effect.Step();
  }
}

/*!
 * Test that the stand is still: on each step of a nod its rows at y 2 and 5 are
 * those of the start, legs on the floor at x 2 and 5 that lean together up to
 * the beam in layer 5.
 */
TEST_F(PumpjackTest, StandsStillOnItsLegs) {
  Frame const start{SeenAfter<Pumpjack>(0u)};
  EXPECT_EQ(start.GetVoxelsX(2u, 0u), 0x24u);
  EXPECT_EQ(start.GetVoxelsX(2u, 5u), 0x18u);
  Pumpjack effect;

  for (uint8_t step{0u}; step < 64u; step++) {
    Frame frame;
    effect.Draw(frame);
    for (uint8_t z{0u}; z < kLedsPerSide; z++) {
      EXPECT_EQ(frame.GetVoxelsX(2u, z), start.GetVoxelsX(2u, z));
      EXPECT_EQ(frame.GetVoxelsX(5u, z), start.GetVoxelsX(2u, z));
    }
    effect.Step();
  }
}

/*!
 * Test that it is not done after 1000 steps: it runs on and on.
 */
TEST_F(PumpjackTest, IsNeverDone) {
  Pumpjack effect;

  StepBy(effect, 1000u);

  EXPECT_FALSE(effect.IsDone());
}

/*!
 * Test that 10 steps in it draws the same on a frame with every voxel lit as on
 * a dark one.
 */
TEST_F(PumpjackTest, DarkensWhatTheFrameHeld) {
  Pumpjack effect;
  StepBy(effect, 10u);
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
TEST_F(PumpjackTest, StepsEach40Milliseconds) {
  Pumpjack const effect;

  EXPECT_EQ(effect.GetMillisecondsPerStep(), 40u);
}

/*!
 * Test that a step takes the time it is made with.
 */
TEST_F(PumpjackTest, StepsEachTimeItIsMadeWith) {
  Pumpjack const effect{25u};

  EXPECT_EQ(effect.GetMillisecondsPerStep(), 25u);
}

}  // namespace
}  // namespace ledcube
