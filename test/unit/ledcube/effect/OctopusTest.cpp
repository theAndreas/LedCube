// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/effect/Octopus.h"

#include <gtest/gtest.h>
#include <stdint.h>

#include "ledcube/Frame.h"
#include "ledcube/animation/Animation.h"
#include "test/support/fixtures/unit/ledcube/effect/OctopusFixture.h"
#include "test/support/frames.h"
#include "test/support/stepping.h"

namespace ledcube {
namespace {

/*!
 * Test that Octopus has the members a Player calls, of the types Animation.h
 * names, as the compiler checks.
 */
TEST_F(OctopusTest, MeetsTheContractOfAnAnimation) {
  static_assert(internal::IsAnimation<Octopus>::value,
                "Octopus is an animation a Player can play");
}

/*!
 * Test that its head keeps still over the arms, in the layers 4 to 7, round and
 * with two dark eyes, 2 voxels deep.
 */
TEST_F(OctopusTest, LooksAtYou) {
  Frame const start{SeenAfter<Octopus>(0u)};
  Frame const later{SeenAfter<Octopus>(40u)};

  EXPECT_EQ(CountLitInLayer(start, 4u), 12u);
  EXPECT_EQ(CountLitInLayer(start, 5u), 28u);
  EXPECT_EQ(CountLitInLayer(start, 6u), 32u);
  EXPECT_EQ(CountLitInLayer(start, 7u), 12u);
  EXPECT_EQ(start.GetVoxelsX(1u, 5u), 0x18u);
  EXPECT_EQ(start.GetVoxelsX(2u, 5u), 0x5Au);
  for (uint8_t z{4u}; z < 8u; z++) {
    EXPECT_EQ(CountInBoth(start, later, z), CountLitInLayer(start, z));
  }
}

/*!
 * Test that the arms reach down to the floor on each step, 8 of them, and
 * spread out: next to the head none is at an edge of the cube, and on the floor
 * none within the 4 voxels about the middle.
 */
TEST_F(OctopusTest, HasEightArms) {
  Octopus effect;

  for (uint8_t step{0u}; step < 128u; step++) {
    Frame frame;
    effect.Draw(frame);
    EXPECT_EQ(CountLitInLayer(frame, 0u), 8u) << "step " << int{step};
    EXPECT_EQ(CountLitAboutTheAxis(frame, 0u), 0u) << "step " << int{step};
    EXPECT_EQ(frame.GetVoxelsX(0u, 3u), 0u) << "step " << int{step};
    EXPECT_EQ(frame.GetVoxelsX(7u, 3u), 0u) << "step " << int{step};
    EXPECT_EQ(frame.GetVoxelsY(0u, 3u), 0u) << "step " << int{step};
    EXPECT_EQ(frame.GetVoxelsY(7u, 3u), 0u) << "step " << int{step};
    effect.Step();
  }
}

/*!
 * Test that an arm waves: that toward x 7 reaches out on the floor to x 7 and
 * draws in to x 6 by turns, and swings between y 3 and y 4.
 */
TEST_F(OctopusTest, WavesItsArms) {
  EXPECT_EQ(SeenAfter<Octopus>(64u).GetVoxelsX(4u, 0u), 0x82u);
  EXPECT_EQ(SeenAfter<Octopus>(32u).GetVoxelsX(4u, 0u), 0x41u);
  EXPECT_EQ(SeenAfter<Octopus>(0u).GetVoxelsX(3u, 0u), 0x41u);
}

/*!
 * Test that it is back at its start after 128 steps, and not after 64.
 */
TEST_F(OctopusTest, StartsAnewAfterARound) {
  Frame const start{SeenAfter<Octopus>(0u)};

  EXPECT_EQ(CountDiffering(start, SeenAfter<Octopus>(128u)), 0u);
  EXPECT_NE(CountDiffering(start, SeenAfter<Octopus>(64u)), 0u);
}

/*!
 * Test that it is not done after 1000 steps: it runs on and on.
 */
TEST_F(OctopusTest, IsNeverDone) {
  Octopus effect;

  StepBy(effect, 1000u);

  EXPECT_FALSE(effect.IsDone());
}

/*!
 * Test that 20 steps in it draws the same on a frame with every voxel lit as on
 * a dark one.
 */
TEST_F(OctopusTest, DarkensWhatTheFrameHeld) {
  Octopus effect;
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
 * Test that a step takes 50 ms where it is made with no time of its own.
 */
TEST_F(OctopusTest, StepsEach50Milliseconds) {
  Octopus const effect;

  EXPECT_EQ(effect.GetMillisecondsPerStep(), 50u);
}

/*!
 * Test that a step takes the time it is made with.
 */
TEST_F(OctopusTest, StepsEachTimeItIsMadeWith) {
  Octopus const effect{25u};

  EXPECT_EQ(effect.GetMillisecondsPerStep(), 25u);
}

}  // namespace
}  // namespace ledcube
