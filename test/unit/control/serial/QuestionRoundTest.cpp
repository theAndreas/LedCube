// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "extras/control/serial/QuestionRound.h"

#include <gtest/gtest.h>
#include <stdint.h>

#include <optional>

namespace control {
namespace {

/*!
 * Test that a round asks its questions in order and then none.
 */
TEST(QuestionRoundTest, AsksEachQuestionOnce) {
  QuestionRound round{2u};
  round.Restart(0u);

  EXPECT_EQ(round.TakeNext(0u, true), 0u);
  EXPECT_EQ(round.TakeNext(1u, true), 1u);
  EXPECT_EQ(round.TakeNext(2u, true), std::nullopt);
}

/*!
 * Test that no question is asked, nor skipped, while the board is busy, so
 * that a message somebody sends waits for one answer at most.
 */
TEST(QuestionRoundTest, WaitsWhileTheBoardIsBusy) {
  QuestionRound round{2u};
  round.Restart(0u);

  EXPECT_EQ(round.TakeNext(0u, false), std::nullopt);

  EXPECT_EQ(round.TakeNext(1u, true), 0u);
}

/*!
 * Test that the next round begins 1 s after the start of the last.
 */
TEST(QuestionRoundTest, BeginsAnewEachSecond) {
  QuestionRound round{1u};
  round.Restart(500u);
  ASSERT_EQ(round.TakeNext(500u, true), 0u);

  EXPECT_EQ(round.TakeNext(1499u, true), std::nullopt);

  EXPECT_EQ(round.TakeNext(1500u, true), 0u);
}

/*!
 * Test that a round that takes longer than 1 s, as with a board that does not
 * answer, goes on to its last question before the next begins.
 */
TEST(QuestionRoundTest, FinishesARoundThatIsSlow) {
  QuestionRound round{2u};
  round.Restart(0u);
  ASSERT_EQ(round.TakeNext(0u, true), 0u);

  EXPECT_EQ(round.TakeNext(5000u, true), 1u);

  EXPECT_EQ(round.TakeNext(5001u, true), 0u);
}

/*!
 * Test that a round restarted amid its questions asks all anew.
 */
TEST(QuestionRoundTest, AsksAllAnewWhenRestarted) {
  QuestionRound round{2u};
  round.Restart(0u);
  ASSERT_EQ(round.TakeNext(0u, true), 0u);

  round.Restart(10u);

  EXPECT_EQ(round.TakeNext(10u, true), 0u);
}

/*!
 * Test that the second is measured right across the overflow of the clock.
 */
TEST(QuestionRoundTest, BeginsAnewAcrossTheOverflowOfTheClock) {
  QuestionRound round{1u};
  round.Restart(UINT32_MAX - 499u);
  ASSERT_EQ(round.TakeNext(UINT32_MAX, true), 0u);

  EXPECT_EQ(round.TakeNext(499u, true), std::nullopt);

  EXPECT_EQ(round.TakeNext(500u, true), 0u);
}

}  // namespace
}  // namespace control
