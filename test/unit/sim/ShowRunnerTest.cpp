// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "sim/ShowRunner.h"

#include <gtest/gtest.h>
#include <stdint.h>

#include "sim/rows.h"
#include "test/support/fixtures/unit/sim/ShowRunnerFixture.h"

namespace ledcube::sim {
namespace {

// Tests 25 ms, two refreshes of 10 ms and half of a third, which waits.
TEST_F(ShowRunnerTest, RunsTheWholeRefreshesOfTheTimeGiven) {
  ShowRunner runner;
  runner.Begin();

  runner.Advance(25);

  EXPECT_EQ(runner.now(), 20u);
}

// Tests 5 ms after 25 ms, which complete the third refresh.
TEST_F(ShowRunnerTest, RunsTheRestOfARefreshAtTheNextAdvance) {
  ShowRunner runner;
  runner.Begin();
  runner.Advance(25);

  runner.Advance(5);

  EXPECT_EQ(runner.now(), 30u);
}

// Tests 5 s at once, as a browser in the background for long passes them,
// cut to the second that an advance runs at most.
TEST_F(ShowRunnerTest, RunsASecondAtMostAtOnce) {
  ShowRunner runner;
  runner.Begin();

  runner.Advance(5000);

  EXPECT_EQ(runner.now(), 1000u);
}

// Tests 1005 ms and then 5 ms: the 5 ms beyond the second are dropped, so
// that the second advance has no whole refresh to run.
TEST_F(ShowRunnerTest, DropsWhatIsBeyondASecondInsteadOfKeepingIt) {
  ShowRunner runner;
  runner.Begin();
  runner.Advance(1005);

  runner.Advance(5);

  EXPECT_EQ(runner.now(), 1000u);
}

// Tests the largest time after a rest of 5 ms, which must not overflow when
// the rest is added: it runs one second.
TEST_F(ShowRunnerTest, RunsASecondOfTheLargestTimeWithTheRestBefore) {
  ShowRunner runner;
  runner.Begin();
  runner.Advance(5);

  runner.Advance(UINT32_MAX);

  EXPECT_EQ(runner.now(), 1000u);
}

// Tests 100 ms, ten refreshes, after which the show has lit a voxel.
TEST_F(ShowRunnerTest, ShowsTheShowOnceBegun) {
  ShowRunner runner;
  runner.Begin();

  runner.Advance(100);

  EXPECT_NE(ToRows(runner.Look()), Rows{});
}

// Tests 100 ms without Begin(), as the cube does not run and lights nothing.
TEST_F(ShowRunnerTest, ShowsNothingBeforeItBegins) {
  ShowRunner runner;

  runner.Advance(100);

  EXPECT_EQ(ToRows(runner.Look()), Rows{});
}

}  // namespace
}  // namespace ledcube::sim
