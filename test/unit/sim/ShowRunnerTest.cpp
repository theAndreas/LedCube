// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "sim/ShowRunner.h"

#include <gtest/gtest.h>
#include <stdint.h>

#include "Arduino.h"
#include "avr/io.h"
#include "sim/rows.h"

namespace ledcube::sim {
namespace {

class ShowRunnerTest : public ::testing::Test {
 protected:
  void TearDown() override {
    mock_pins = MockPins{};
    ResetMockSpi();
  }
};

TEST_F(ShowRunnerTest, RunsTheWholeRefreshesOfTheTimeGiven) {
  ShowRunner runner;
  runner.Begin();

  runner.Advance(25);

  EXPECT_EQ(runner.now(), 20u);
}

TEST_F(ShowRunnerTest, RunsTheRestOfARefreshAtTheNextAdvance) {
  ShowRunner runner;
  runner.Begin();
  runner.Advance(25);

  runner.Advance(5);

  EXPECT_EQ(runner.now(), 30u);
}

TEST_F(ShowRunnerTest, RunsASecondAtMostAtOnce) {
  ShowRunner runner;
  runner.Begin();

  runner.Advance(5000);

  EXPECT_EQ(runner.now(), 1000u);
}

TEST_F(ShowRunnerTest, DropsWhatIsBeyondASecondInsteadOfKeepingIt) {
  ShowRunner runner;
  runner.Begin();
  runner.Advance(1005);

  runner.Advance(5);

  EXPECT_EQ(runner.now(), 1000u);
}

TEST_F(ShowRunnerTest, RunsASecondOfTheLargestTimeWithTheRestBefore) {
  ShowRunner runner;
  runner.Begin();
  runner.Advance(5);

  runner.Advance(UINT32_MAX);

  EXPECT_EQ(runner.now(), 1000u);
}

TEST_F(ShowRunnerTest, ShowsTheShowOnceBegun) {
  ShowRunner runner;
  runner.Begin();

  runner.Advance(100);

  EXPECT_NE(ToRows(runner.Look()), Rows{});
}

TEST_F(ShowRunnerTest, ShowsNothingBeforeItBegins) {
  ShowRunner runner;

  runner.Advance(100);

  EXPECT_EQ(ToRows(runner.Look()), Rows{});
}

}  // namespace
}  // namespace ledcube::sim
