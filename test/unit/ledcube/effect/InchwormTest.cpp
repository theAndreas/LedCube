// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/effect/Inchworm.h"

#include <gtest/gtest.h>
#include <stdint.h>

#include "ledcube/Frame.h"
#include "ledcube/animation/Animation.h"
#include "test/support/fixtures/unit/ledcube/effect/InchwormFixture.h"
#include "test/support/frames.h"
#include "test/support/stepping.h"

namespace ledcube {
namespace {

/*!
 * Test that Inchworm has the members a Player calls, of the types Animation.h
 * names, as the compiler checks.
 */
TEST_F(InchwormTest, MeetsTheContractOfAnAnimation) {
  static_assert(internal::IsAnimation<Inchworm>::value,
                "Inchworm is an animation a Player can play");
}

/*!
 * Test that it lies flat, 2 voxels high, at the start of each of 6 loops, 32
 * steps each, and stands 6 voxels high in the middle of each.
 */
TEST_F(InchwormTest, ArchesItsBackInEachLoop) {
  Inchworm effect;

  for (uint8_t loop{0u}; loop < 6u; loop++) {
    Frame flat;
    Frame arched;
    effect.Draw(flat);
    StepBy(effect, 16u);
    effect.Draw(arched);
    StepBy(effect, 16u);
    EXPECT_EQ(LitLayers(flat), 0x03u) << "loop " << int{loop};
    EXPECT_EQ(LitLayers(arched), 0x3Fu) << "loop " << int{loop};
  }
}

/*!
 * Test that its head holds on for the first 16 steps, while its tail draws near
 * by 4 voxels.
 */
TEST_F(InchwormTest, DrawsItsTailUpToItsHead) {
  Inchworm effect;

  for (uint8_t step{0u}; step <= 16u; step++) {
    Frame frame;
    effect.Draw(frame);
    EXPECT_EQ(frame.GetVoxel(7u, 2u, 0u), 1u) << "step " << int{step};
    EXPECT_EQ(frame.GetVoxel(7u, 3u, 0u), 0u) << "step " << int{step};
    effect.Step();
  }

  EXPECT_EQ(SeenAfter<Inchworm>(0u).GetVoxel(0u, 0u, 0u), 1u);
  EXPECT_EQ(SeenAfter<Inchworm>(16u).GetVoxel(3u, 0u, 0u), 0u);
  EXPECT_EQ(SeenAfter<Inchworm>(16u).GetVoxel(4u, 0u, 0u), 1u);
}

/*!
 * Test that its tail holds on for the next 16 steps, while its head reaches out
 * by 4 voxels.
 */
TEST_F(InchwormTest, ReachesOutWithItsHead) {
  Inchworm effect;
  StepBy(effect, 16u);

  for (uint8_t step{16u}; step <= 32u; step++) {
    Frame frame;
    effect.Draw(frame);
    EXPECT_EQ(frame.GetVoxel(4u, 0u, 0u), 1u) << "step " << int{step};
    EXPECT_EQ(frame.GetVoxel(3u, 0u, 0u), 0u) << "step " << int{step};
    effect.Step();
  }

  EXPECT_EQ(SeenAfter<Inchworm>(32u).GetVoxel(7u, 6u, 0u), 1u);
  EXPECT_EQ(SeenAfter<Inchworm>(32u).GetVoxel(7u, 7u, 0u), 0u);
}

/*!
 * Test that it stays in one piece within the 2 voxels along the side faces,
 * over a round of 192 steps, and comes past all four corners.
 */
TEST_F(InchwormTest, CrawlsRoundTheEdgeOfTheFloor) {
  Inchworm effect;
  Frame seen;

  for (uint8_t step{0u}; step < 192u; step++) {
    Frame frame;
    effect.Draw(frame);
    EXPECT_EQ(CountLitOffTheEdge(frame), 0u) << "step " << int{step};
    EXPECT_TRUE(HangsTogether(frame)) << "step " << int{step};
    AddLit(seen, frame);
    effect.Step();
  }

  EXPECT_EQ(CountLitInLayer(seen, 0u), 48u);
}

/*!
 * Test that it is back at its start after a round of 192 steps, and opposite it
 * after half of one.
 */
TEST_F(InchwormTest, IsBackAfterARound) {
  Frame const start{SeenAfter<Inchworm>(0u)};
  Frame const opposite{SeenAfter<Inchworm>(96u)};

  EXPECT_EQ(CountDiffering(start, SeenAfter<Inchworm>(192u)), 0u);
  EXPECT_EQ(start.GetVoxel(0u, 0u, 0u), 1u);
  EXPECT_EQ(opposite.GetVoxel(7u, 7u, 0u), 1u);
  EXPECT_EQ(opposite.GetVoxel(0u, 0u, 0u), 0u);
}

/*!
 * Test that it is not done after 1000 steps: it runs on and on.
 */
TEST_F(InchwormTest, IsNeverDone) {
  Inchworm effect;

  StepBy(effect, 1000u);

  EXPECT_FALSE(effect.IsDone());
}

/*!
 * Test that 10 steps in it draws the same on a frame with every voxel lit as on
 * a dark one.
 */
TEST_F(InchwormTest, DarkensWhatTheFrameHeld) {
  Inchworm effect;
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
TEST_F(InchwormTest, StepsEach40Milliseconds) {
  Inchworm const effect;

  EXPECT_EQ(effect.GetMillisecondsPerStep(), 40u);
}

/*!
 * Test that a step takes the time it is made with.
 */
TEST_F(InchwormTest, StepsEachTimeItIsMadeWith) {
  Inchworm const effect{25u};

  EXPECT_EQ(effect.GetMillisecondsPerStep(), 25u);
}

}  // namespace
}  // namespace ledcube
