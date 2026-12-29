// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/effect/Metronome.h"

#include <gtest/gtest.h>
#include <stdint.h>
#include <utl/bit.h>

#include "ledcube/Frame.h"
#include "ledcube/animation/Animation.h"
#include "test/support/fixtures/unit/ledcube/effect/MetronomeFixture.h"
#include "test/support/frames.h"
#include "test/support/stepping.h"

namespace ledcube {
namespace {

/*!
 * Test that Metronome has the members a Player calls, of the types Animation.h
 * names, as the compiler checks.
 */
TEST_F(MetronomeTest, MeetsTheContractOfAnAnimation) {
  static_assert(internal::IsAnimation<Metronome>::value,
                "Metronome is an animation a Player can play");
}

/*!
 * Test that its hand swings: at the start its tip is at x 4, after a quarter of
 * a swing, 16 steps, at x 7, and after three quarters at x 0.
 */
TEST_F(MetronomeTest, SwingsItsHand) {
  EXPECT_EQ(SeenAfter<Metronome>(0u).GetVoxelsX(3u, 7u), 0x10u);
  EXPECT_EQ(SeenAfter<Metronome>(16u).GetVoxelsX(3u, 7u), 0x80u);
  EXPECT_EQ(SeenAfter<Metronome>(48u).GetVoxelsX(3u, 7u), 0x01u);
}

/*!
 * Test that the weight swings with the hand, 2 voxels wide and high, but not as
 * far as its tip: at x 3 and 4, then 5 and 6, then 1 and 2, in the layers 5 and
 * 6.
 */
TEST_F(MetronomeTest, SwingsItsWeight) {
  for (uint8_t z{5u}; z <= 6u; z++) {
    EXPECT_EQ(SeenAfter<Metronome>(0u).GetVoxelsX(2u, z), 0x18u);
    EXPECT_EQ(SeenAfter<Metronome>(16u).GetVoxelsX(2u, z), 0x60u);
    EXPECT_EQ(SeenAfter<Metronome>(48u).GetVoxelsX(2u, z), 0x06u);
  }
}

/*!
 * Test that the weight stays on the hand at the fastest beat too, where it is
 * lowest: from step 474 to 583 it lights a voxel of the hand's in its lower
 * layer on each step, and swings from x 2 to x 5.
 */
TEST_F(MetronomeTest, KeepsItsWeightOnTheHand) {
  Metronome effect;
  StepBy(effect, 474u);
  uint8_t passed{0u};

  for (uint16_t step{474u}; step < 584u; step++) {
    Frame frame;
    effect.Draw(frame);
    uint8_t const weight{frame.GetVoxelsX(2u, 2u)};
    // The hand is seen in its own row, where the weight covers it if it is on
    // it.
    EXPECT_EQ(frame.GetVoxelsX(3u, 2u), weight) << "step " << step;
    passed = utl::Bit<uint8_t>::Combine(passed, weight);
    effect.Step();
  }

  EXPECT_EQ(passed, 0x3Cu);
}

/*!
 * Test that the weight sinks by a layer after each three swings and the hand
 * beats faster then: after 192 steps, 154 more, 128 more, and after 110 more it
 * is at the top again.
 */
TEST_F(MetronomeTest, BeatsFasterAsItsWeightSinks) {
  EXPECT_EQ(LayerOfTheWeight(SeenAfter<Metronome>(191u)), 5u);
  EXPECT_EQ(LayerOfTheWeight(SeenAfter<Metronome>(192u)), 4u);
  EXPECT_EQ(LayerOfTheWeight(SeenAfter<Metronome>(345u)), 4u);
  EXPECT_EQ(LayerOfTheWeight(SeenAfter<Metronome>(346u)), 3u);
  EXPECT_EQ(LayerOfTheWeight(SeenAfter<Metronome>(473u)), 3u);
  EXPECT_EQ(LayerOfTheWeight(SeenAfter<Metronome>(474u)), 2u);
  EXPECT_EQ(LayerOfTheWeight(SeenAfter<Metronome>(583u)), 2u);
  EXPECT_EQ(LayerOfTheWeight(SeenAfter<Metronome>(584u)), 5u);
}

/*!
 * Test that the case stands still: its foot of 6 x 4 voxels on the floor, and
 * its two edges behind the hand, which lean together.
 */
TEST_F(MetronomeTest, StandsOnItsFoot) {
  Frame const frame{SeenAfter<Metronome>(16u)};

  EXPECT_EQ(CountLitInLayer(frame, 0u), 24u);
  EXPECT_EQ(frame.GetVoxelsX(5u, 1u), 0x42u);
  EXPECT_EQ(frame.GetVoxelsX(5u, 3u), 0x24u);
  EXPECT_EQ(frame.GetVoxelsX(5u, 6u), 0x18u);
}

/*!
 * Test that it is not done after 1000 steps: it runs on and on.
 */
TEST_F(MetronomeTest, IsNeverDone) {
  Metronome effect;

  StepBy(effect, 1000u);

  EXPECT_FALSE(effect.IsDone());
}

/*!
 * Test that 20 steps in it draws the same on a frame with every voxel lit as on
 * a dark one.
 */
TEST_F(MetronomeTest, DarkensWhatTheFrameHeld) {
  Metronome effect;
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
 * Test that a step takes 30 ms where it is made with no time of its own.
 */
TEST_F(MetronomeTest, StepsEach30Milliseconds) {
  Metronome const effect;

  EXPECT_EQ(effect.GetMillisecondsPerStep(), 30u);
}

/*!
 * Test that a step takes the time it is made with.
 */
TEST_F(MetronomeTest, StepsEachTimeItIsMadeWith) {
  Metronome const effect{25u};

  EXPECT_EQ(effect.GetMillisecondsPerStep(), 25u);
}

}  // namespace
}  // namespace ledcube
