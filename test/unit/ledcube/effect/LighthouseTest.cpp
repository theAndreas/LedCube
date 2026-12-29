// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/effect/Lighthouse.h"

#include <gtest/gtest.h>
#include <stdint.h>

#include "ledcube/Frame.h"
#include "ledcube/animation/Animation.h"
#include "test/support/fixtures/unit/ledcube/effect/LighthouseFixture.h"
#include "test/support/frames.h"
#include "test/support/stepping.h"

namespace ledcube {
namespace {

/*!
 * Test that Lighthouse has the members a Player calls, of the types Animation.h
 * names, as the compiler checks.
 */
TEST_F(LighthouseTest, MeetsTheContractOfAnAnimation) {
  static_assert(internal::IsAnimation<Lighthouse>::value,
                "Lighthouse is an animation a Player can play");
}

/*!
 * Test that the tower stands through a round: 4 columns up to layer 6, and
 * nothing in the top layer.
 */
TEST_F(LighthouseTest, StandsInTheSea) {
  Lighthouse effect;

  for (uint8_t step{0u}; step < 128u; step++) {
    Frame frame;
    effect.Draw(frame);
    for (uint8_t z{0u}; z <= 6u; z++) {
      EXPECT_EQ(CountLitAboutTheAxis(frame, z), 4u) << "step " << int{step};
    }
    EXPECT_EQ(CountLitInLayer(frame, 7u), 0u) << "step " << int{step};
    effect.Step();
  }
}

/*!
 * Test that the beam sweeps round: at the start it reaches the face at x 7, and
 * a quarter of a turn, 32 steps, later the next one, each time that face alone.
 */
TEST_F(LighthouseTest, SweepsItsBeamRound) {
  EXPECT_EQ(FacesOfTheBeam(SeenAfter<Lighthouse>(0u)), "x7");
  EXPECT_EQ(FacesOfTheBeam(SeenAfter<Lighthouse>(32u)), "y7");
  EXPECT_EQ(FacesOfTheBeam(SeenAfter<Lighthouse>(64u)), "x0");
  EXPECT_EQ(FacesOfTheBeam(SeenAfter<Lighthouse>(96u)), "y0");
}

/*!
 * Test that the beam lies in the layers 5 and 6, alike in both, widens outward,
 * and is lit at each step of a round.
 */
TEST_F(LighthouseTest, WidensItsBeam) {
  Lighthouse effect;

  for (uint8_t step{0u}; step < 128u; step++) {
    Frame frame;
    effect.Draw(frame);
    EXPECT_GE(CountLitInLayer(frame, 5u), 4u + 5u) << "step " << int{step};
    EXPECT_EQ(CountLitInLayer(frame, 5u), CountLitInLayer(frame, 6u));
    EXPECT_EQ(CountLitInLayer(frame, 4u), 4u) << "step " << int{step};
    effect.Step();
  }

  Frame const start{SeenAfter<Lighthouse>(0u)};
  EXPECT_EQ(CountInColumnOfTheBeam(start, 5u), 2u);
  EXPECT_EQ(CountInColumnOfTheBeam(start, 7u), 4u);
}

/*!
 * Test that waves run across the sea: the floor beside the tower is lit in part
 * and changes within 16 steps.
 */
TEST_F(LighthouseTest, HasWavesAroundIt) {
  Frame const start{SeenAfter<Lighthouse>(0u)};
  Frame const later{SeenAfter<Lighthouse>(16u)};

  EXPECT_GT(CountLitInLayer(start, 0u), 4u);
  EXPECT_LT(CountLitInLayer(start, 0u), 48u);
  EXPECT_NE(CountInBoth(start, later, 0u), CountLitInLayer(start, 0u));
}

/*!
 * Test that it shows its start again after a round of 128 steps.
 */
TEST_F(LighthouseTest, StartsAnewAfterARound) {
  Frame const start{SeenAfter<Lighthouse>(0u)};

  EXPECT_EQ(CountDiffering(start, SeenAfter<Lighthouse>(128u)), 0u);
}

/*!
 * Test that it is not done after 1000 steps: it runs on and on.
 */
TEST_F(LighthouseTest, IsNeverDone) {
  Lighthouse effect;

  StepBy(effect, 1000u);

  EXPECT_FALSE(effect.IsDone());
}

/*!
 * Test that 40 steps in it draws the same on a frame with every voxel lit as on
 * a dark one.
 */
TEST_F(LighthouseTest, DarkensWhatTheFrameHeld) {
  Lighthouse effect;
  StepBy(effect, 40u);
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
TEST_F(LighthouseTest, StepsEach30Milliseconds) {
  Lighthouse const effect;

  EXPECT_EQ(effect.GetMillisecondsPerStep(), 30u);
}

/*!
 * Test that a step takes the time it is made with.
 */
TEST_F(LighthouseTest, StepsEachTimeItIsMadeWith) {
  Lighthouse const effect{25u};

  EXPECT_EQ(effect.GetMillisecondsPerStep(), 25u);
}

}  // namespace
}  // namespace ledcube
