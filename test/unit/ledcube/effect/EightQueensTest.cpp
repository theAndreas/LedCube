// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/effect/EightQueens.h"

#include <gtest/gtest.h>
#include <stdint.h>

#include <set>
#include <string>

#include "ledcube/Frame.h"
#include "ledcube/animation/Animation.h"
#include "test/support/fixtures/unit/ledcube/effect/EightQueensFixture.h"
#include "test/support/frames.h"
#include "test/support/stepping.h"

namespace ledcube {
namespace {

/*!
 * Test that EightQueens has the members a Player calls, of the types
 * Animation.h names, as the compiler checks.
 */
TEST_F(EightQueensTest, MeetsTheContractOfAnAnimation) {
  static_assert(internal::IsAnimation<EightQueens>::value,
                "EightQueens is an animation a Player can play");
}

/*!
 * Test that the first queen stays on the first field, as nothing threatens it,
 * and the second one goes on until it is not threatened any more, on its third.
 *
 * - The one that searches is 2 voxels high, the one in its place 4.
 * - The floor shows the 22 fields the first queen threatens, with its own.
 */
TEST_F(EightQueensTest, SearchesRowByRow) {
  EXPECT_EQ(SeenAfter<EightQueens>(0u).GetVoxelsZ(0u, 0u), 0x06u);
  EXPECT_EQ(CountLit(SeenAfter<EightQueens>(0u)), 2u);
  EXPECT_EQ(SeenAfter<EightQueens>(1u).GetVoxelsZ(0u, 0u), 0x1Fu);
  EXPECT_EQ(CountLitInLayer(SeenAfter<EightQueens>(1u), 0u), 22u);
  EXPECT_EQ(SeenAfter<EightQueens>(1u).GetVoxelsX(1u, 1u), 0x01u);
  EXPECT_EQ(SeenAfter<EightQueens>(2u).GetVoxelsX(1u, 1u), 0x02u);
  EXPECT_EQ(SeenAfter<EightQueens>(3u).GetVoxelsX(1u, 1u), 0x04u);
  EXPECT_EQ(SeenAfter<EightQueens>(4u).GetVoxelsZ(2u, 1u), 0x1Fu);
  EXPECT_EQ(SeenAfter<EightQueens>(4u).GetVoxelsX(2u, 1u), 0x01u);
}

/*!
 * Test that a queen threatens its row, its column and both diagonals: the
 * fields of that at x 0, y 0, row by row.
 */
TEST_F(EightQueensTest, ShowsTheThreatenedFields) {
  Frame const frame{SeenAfter<EightQueens>(1u)};

  EXPECT_EQ(frame.GetVoxelsX(0u, 0u), 0xFFu);
  EXPECT_EQ(frame.GetVoxelsX(1u, 0u), 0x03u);
  EXPECT_EQ(frame.GetVoxelsX(2u, 0u), 0x05u);
  EXPECT_EQ(frame.GetVoxelsX(7u, 0u), 0x81u);
}

/*!
 * Test that the first solution is found after 875 steps, the queens of the rows
 * at x 0, 4, 7, 5, 2, 6, 1 and 3, and shown in the height of the cube, alone,
 * for 50 steps.
 */
TEST_F(EightQueensTest, ShowsASolution) {
  EXPECT_EQ(CountLitInLayer(SeenAfter<EightQueens>(875u), 7u), 0u);
  Frame const shown{SeenAfter<EightQueens>(876u)};

  EXPECT_EQ(PlacesOfTheQueens(shown), "04752613");
  EXPECT_EQ(CountLit(shown), 64u);
  EXPECT_EQ(CountDiffering(shown, SeenAfter<EightQueens>(925u)), 0u);
  EXPECT_EQ(CountLitInLayer(SeenAfter<EightQueens>(926u), 7u), 0u);
}

/*!
 * Test that the search goes on until it has shown each of the 92 solutions
 * once, no queen of any of them threatened by another, and begins anew then
 * with the first.
 */
TEST_F(EightQueensTest, FindsEachSolution) {
  std::set<std::string> solutions;
  EightQueens effect;

  for (uint8_t i{0u}; i < 92u; i++) {
    std::string const places{NextSolution(effect)};
    EXPECT_TRUE(IsSolution(places)) << places;
    solutions.insert(places);
  }
  EXPECT_EQ(solutions.size(), 92u);
  EXPECT_EQ(NextSolution(effect), "04752613");
}

/*!
 * Test that it is not done after 1000 steps: it runs on and on.
 */
TEST_F(EightQueensTest, IsNeverDone) {
  EightQueens effect;

  StepBy(effect, 1000u);

  EXPECT_FALSE(effect.IsDone());
}

/*!
 * Test that 300 steps in it draws the same on a frame with every voxel lit as
 * on a dark one.
 */
TEST_F(EightQueensTest, DarkensWhatTheFrameHeld) {
  EightQueens effect;
  StepBy(effect, 300u);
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
TEST_F(EightQueensTest, StepsEach40Milliseconds) {
  EightQueens const effect;

  EXPECT_EQ(effect.GetMillisecondsPerStep(), 40u);
}

/*!
 * Test that a step takes the time it is made with.
 */
TEST_F(EightQueensTest, StepsEachTimeItIsMadeWith) {
  EightQueens const effect{25u};

  EXPECT_EQ(effect.GetMillisecondsPerStep(), 25u);
}

}  // namespace
}  // namespace ledcube
