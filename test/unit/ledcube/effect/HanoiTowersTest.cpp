// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/effect/HanoiTowers.h"

#include <gtest/gtest.h>
#include <stdint.h>

#include "ledcube/Frame.h"
#include "ledcube/animation/Animation.h"
#include "test/support/fixtures/unit/ledcube/effect/HanoiTowersFixture.h"
#include "test/support/frames.h"
#include "test/support/stepping.h"

namespace ledcube {
namespace {

/*!
 * Test that HanoiTowers has the members a Player calls, of the types
 * Animation.h names, as the compiler checks.
 */
TEST_F(HanoiTowersTest, MeetsTheContractOfAnAnimation) {
  static_assert(internal::IsAnimation<HanoiTowers>::value,
                "HanoiTowers is an animation a Player can play");
}

/*!
 * Test that at the start the three discs stand on one another at x 0 to 3 and y
 * 0 to 3, the largest lowest: 16, 12 and 4 voxels a layer, 2 layers each.
 */
TEST_F(HanoiTowersTest, StartsWithATower) {
  Frame const start{SeenAfter<HanoiTowers>(0u)};

  EXPECT_EQ(TowerAt(start, Corner{0u, 0u}), "16 16 12 12 4 4 0 0");
  EXPECT_EQ(TowerAt(start, Corner{4u, 0u}), "0 0 0 0 0 0 0 0");
  EXPECT_EQ(TowerAt(start, Corner{0u, 4u}), "0 0 0 0 0 0 0 0");
}

/*!
 * Test that the first three moves are those of the puzzle, each of 19 steps:
 * the smallest disc to x 4, the next to y 4, and the smallest onto it.
 */
TEST_F(HanoiTowersTest, MovesADiscAtATime) {
  Frame const first{SeenAfter<HanoiTowers>(19u)};
  Frame const second{SeenAfter<HanoiTowers>(38u)};
  Frame const third{SeenAfter<HanoiTowers>(57u)};

  EXPECT_EQ(TowerAt(first, Corner{0u, 0u}), "16 16 12 12 0 0 0 0");
  EXPECT_EQ(TowerAt(first, Corner{4u, 0u}), "4 4 0 0 0 0 0 0");
  EXPECT_EQ(TowerAt(second, Corner{0u, 0u}), "16 16 0 0 0 0 0 0");
  EXPECT_EQ(TowerAt(second, Corner{0u, 4u}), "12 12 0 0 0 0 0 0");
  EXPECT_EQ(TowerAt(third, Corner{0u, 4u}), "12 12 4 4 0 0 0 0");
}

/*!
 * Test that the tower stands on the next place after seven moves, 133 steps, on
 * the last one after as many again, and where it began after 399.
 */
TEST_F(HanoiTowersTest, MovesTheTowerRound) {
  Frame const next{SeenAfter<HanoiTowers>(133u)};
  Frame const last{SeenAfter<HanoiTowers>(266u)};
  Frame const start{SeenAfter<HanoiTowers>(399u)};

  EXPECT_EQ(TowerAt(next, Corner{4u, 0u}), "16 16 12 12 4 4 0 0");
  EXPECT_EQ(TowerAt(last, Corner{0u, 4u}), "16 16 12 12 4 4 0 0");
  EXPECT_EQ(TowerAt(start, Corner{0u, 0u}), "16 16 12 12 4 4 0 0");
}

/*!
 * Test that a disc is lifted, moved over the others and let down.
 *
 * - After 2 steps the smallest is in the highest layers, over its place.
 * - After 8 it is halfway to the next place, at x 3 and 4.
 * - After 13 it is over the next place, 3 layers lower.
 */
TEST_F(HanoiTowersTest, LiftsADiscOverTheOthers) {
  Frame const lifted{SeenAfter<HanoiTowers>(2u)};
  Frame const halfway{SeenAfter<HanoiTowers>(8u)};
  Frame const lowered{SeenAfter<HanoiTowers>(13u)};

  EXPECT_EQ(TowerAt(lifted, Corner{0u, 0u}), "16 16 12 12 0 0 4 4");
  EXPECT_EQ(halfway.GetVoxelsX(1u, 7u), 0x18u);
  EXPECT_EQ(TowerAt(lowered, Corner{4u, 0u}), "0 0 0 4 4 0 0 0");
}

/*!
 * Test that no disc passes through another: on each step of a round all 64
 * voxels of the three are lit.
 */
TEST_F(HanoiTowersTest, KeepsItsDiscsApart) {
  HanoiTowers effect;

  for (uint16_t step{0u}; step < 399u; step++) {
    Frame frame;
    effect.Draw(frame);
    EXPECT_EQ(CountLit(frame), 64u) << "step " << step;
    effect.Step();
  }
}

/*!
 * Test that it is not done after 1000 steps: it runs on and on.
 */
TEST_F(HanoiTowersTest, IsNeverDone) {
  HanoiTowers effect;

  StepBy(effect, 1000u);

  EXPECT_FALSE(effect.IsDone());
}

/*!
 * Test that 10 steps in it draws the same on a frame with every voxel lit as on
 * a dark one.
 */
TEST_F(HanoiTowersTest, DarkensWhatTheFrameHeld) {
  HanoiTowers effect;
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
 * Test that a step takes 60 ms where it is made with no time of its own.
 */
TEST_F(HanoiTowersTest, StepsEach60Milliseconds) {
  HanoiTowers const effect;

  EXPECT_EQ(effect.GetMillisecondsPerStep(), 60u);
}

/*!
 * Test that a step takes the time it is made with.
 */
TEST_F(HanoiTowersTest, StepsEachTimeItIsMadeWith) {
  HanoiTowers const effect{25u};

  EXPECT_EQ(effect.GetMillisecondsPerStep(), 25u);
}

}  // namespace
}  // namespace ledcube
