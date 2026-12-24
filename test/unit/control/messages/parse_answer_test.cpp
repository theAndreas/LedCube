// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "extras/control/messages/parse_answer.h"

#include <gtest/gtest.h>

#include "test/support/fixtures/unit/control/messages/parse_answer_fixture.h"

namespace control {
namespace {

/*!
 * Test that an answer gives its message and its values in their order.
 */
TEST(ParseAnswerTest, GivesTheMessageAndItsValues) {
  Answer const answer{ParseAnswer("3 E=5 S=40")};

  ASSERT_NE(answer.message, nullptr);
  EXPECT_EQ(answer.message->number, 3u);
  EXPECT_EQ(PartsOf(answer), (Parts{"E=5", "S=40"}));
}

/*!
 * Test that an error of an option stands among the values, by its code and
 * the option's letter.
 */
TEST(ParseAnswerTest, GivesAnErrorOfAnOption) {
  EXPECT_EQ(PartsOf(ParseAnswer("3 Error=4:E E=0")), (Parts{"!4:E", "E=0"}));
}

/*!
 * Test that an error alone, of a line that names no message, has no message.
 */
TEST(ParseAnswerTest, GivesAnErrorAloneWithoutAMessage) {
  Answer const answer{ParseAnswer("Error=2")};

  EXPECT_EQ(answer.message, nullptr);
  EXPECT_EQ(PartsOf(answer), (Parts{"!2:"}));
}

/*!
 * Test that a text, the last option of message 5, keeps its spaces and what
 * looks like a value or an error in it.
 */
TEST(ParseAnswerTest, TakesATextToTheEndOfTheLine) {
  EXPECT_EQ(PartsOf(ParseAnswer("5 K=2 S=80 T=Hi K=1 Error=2")),
            (Parts{"K=2", "S=80", "T=Hi K=1 Error=2"}));
}

/*!
 * Test that a text sent empty is a value without anything in it.
 */
TEST(ParseAnswerTest, GivesAnEmptyText) {
  EXPECT_EQ(PartsOf(ParseAnswer("5 K=0 S=80 T=")),
            (Parts{"K=0", "S=80", "T="}));
}

/*!
 * Test that what is neither a value nor an error is left out.
 */
TEST(ParseAnswerTest, LeavesOutWhatIsNoValue) {
  EXPECT_EQ(PartsOf(ParseAnswer("2 hello B=7")), (Parts{"B=7"}));
}

/*!
 * Test that a line without the number of a message in front is no answer.
 */
TEST(ParseAnswerTest, GivesNothingOfALineThatIsNoAnswer) {
  EXPECT_EQ(PartsOf(ParseAnswer("9 B=1")), Parts{});
  EXPECT_EQ(PartsOf(ParseAnswer("300 B=1")), Parts{});
  EXPECT_EQ(PartsOf(ParseAnswer("hello B=1")), Parts{});
  EXPECT_EQ(PartsOf(ParseAnswer("")), Parts{});
}

}  // namespace
}  // namespace control
