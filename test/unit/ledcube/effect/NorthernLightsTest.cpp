// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/effect/NorthernLights.h"

#include <gtest/gtest.h>
#include <stdint.h>

#include <string>

#include "ledcube/Frame.h"
#include "ledcube/animation/Animation.h"
#include "test/support/fixtures/unit/ledcube/effect/NorthernLightsFixture.h"
#include "test/support/frames.h"
#include "test/support/stepping.h"

namespace ledcube {
namespace {

/*!
 * Test that NorthernLights has the members a Player calls, of the types
 * Animation.h names, as the compiler checks.
 */
TEST_F(NorthernLightsTest, MeetsTheContractOfAnAnimation) {
  static_assert(internal::IsAnimation<NorthernLights>::value,
                "NorthernLights is an animation a Player can play");
}

/*!
 * Test that on each step both curtains hang along the whole cube: the near one,
 * at y 0 to 2, and the far one, at y 4 to 6, each light one column at each x,
 * and nothing lies between them.
 */
TEST_F(NorthernLightsTest, HangsTwoCurtains) {
  NorthernLights effect;

  for (uint16_t step{0u}; step < 256u; step++) {
    Frame frame;
    effect.Draw(frame);
    EXPECT_EQ(HeightsOfTheRays(frame, Hanging{0u, 1u}).find('?'),
              std::string::npos)
        << "step " << step;
    EXPECT_EQ(HeightsOfTheRays(frame, Hanging{4u, 3u}).find('?'),
              std::string::npos)
        << "step " << step;
    EXPECT_EQ(CountLitAtY(frame, 3u), 0u) << "step " << step;
    EXPECT_EQ(CountLitAtY(frame, 7u), 0u) << "step " << step;
    effect.Step();
  }
}

/*!
 * Test that the rays begin at the layers 1 and 3, and that they are of
 * different heights: 2 voxels to 5.
 */
TEST_F(NorthernLightsTest, LetsItsRaysReachHigherAndLower) {
  Frame const start{SeenAfter<NorthernLights>(0u)};

  EXPECT_EQ(CountLitInLayer(start, 0u), 0u);
  EXPECT_EQ(HeightsOfTheRays(start, Hanging{0u, 1u}), "4 5 3 2 5 4 2 3");
  EXPECT_EQ(HeightsOfTheRays(start, Hanging{4u, 3u}), "4 5 3 2 5 4 2 3");
}

/*!
 * Test that the curtains fold and drift: the near one bulges to y 2 at x 1 to 3
 * at the start, and after half a round of 128 steps to y 0 there.
 */
TEST_F(NorthernLightsTest, FoldsItsCurtains) {
  Frame const start{SeenAfter<NorthernLights>(0u)};
  Frame const half{SeenAfter<NorthernLights>(128u)};

  EXPECT_EQ(start.GetVoxelsX(2u, 1u), 0x0Eu);
  EXPECT_EQ(half.GetVoxelsX(2u, 1u), 0xC0u);
  EXPECT_NE(half.GetVoxel(2u, 0u, 1u), 0u);
}

/*!
 * Test that the two curtains drift against each other: 8 steps on, the far one
 * folds, and its rays are, as those of the near one 8 steps before the round is
 * over.
 */
TEST_F(NorthernLightsTest, DriftsInBothDirections) {
  Frame const later{SeenAfter<NorthernLights>(8u)};
  Frame const before{SeenAfter<NorthernLights>(248u)};

  for (uint8_t y{0u}; y < 3u; y++) {
    auto const far_y{static_cast<uint8_t>(y + 4u)};
    EXPECT_EQ(later.GetVoxelsX(far_y, 3u), before.GetVoxelsX(y, 1u))
        << "y " << int{y};
  }
  EXPECT_EQ(HeightsOfTheRays(later, Hanging{4u, 3u}),
            HeightsOfTheRays(before, Hanging{0u, 1u}));
}

/*!
 * Test that the light runs along the curtains faster than they fold: 8 steps
 * on, the rays of the near one are of other heights than at the start.
 */
TEST_F(NorthernLightsTest, LetsTheLightRunAlong) {
  Frame const later{SeenAfter<NorthernLights>(8u)};

  EXPECT_EQ(HeightsOfTheRays(later, Hanging{0u, 1u}), "4 5 2 3 5 4 2 4");
}

/*!
 * Test that it is back at its start after 256 steps, and not after 128.
 */
TEST_F(NorthernLightsTest, StartsAnewAfterARound) {
  Frame const start{SeenAfter<NorthernLights>(0u)};

  EXPECT_EQ(CountDiffering(start, SeenAfter<NorthernLights>(256u)), 0u);
  EXPECT_NE(CountDiffering(start, SeenAfter<NorthernLights>(128u)), 0u);
}

/*!
 * Test that it is not done after 1000 steps: it runs on and on.
 */
TEST_F(NorthernLightsTest, IsNeverDone) {
  NorthernLights effect;

  StepBy(effect, 1000u);

  EXPECT_FALSE(effect.IsDone());
}

/*!
 * Test that 20 steps in it draws the same on a frame with every voxel lit as on
 * a dark one.
 */
TEST_F(NorthernLightsTest, DarkensWhatTheFrameHeld) {
  NorthernLights effect;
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
TEST_F(NorthernLightsTest, StepsEach60Milliseconds) {
  NorthernLights const effect;

  EXPECT_EQ(effect.GetMillisecondsPerStep(), 60u);
}

/*!
 * Test that a step takes the time it is made with.
 */
TEST_F(NorthernLightsTest, StepsEachTimeItIsMadeWith) {
  NorthernLights const effect{25u};

  EXPECT_EQ(effect.GetMillisecondsPerStep(), 25u);
}

}  // namespace
}  // namespace ledcube
