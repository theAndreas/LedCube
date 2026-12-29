// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "extras/control/messages/describe_answer.h"

#include <gtest/gtest.h>

namespace control {
namespace {

/*!
 * Test that an answer is read into the label of its message and a line for
 * each value, a value the catalog names by its name and its number.
 */
TEST(DescribeAnswerTest, ReadsAnAnswerIntoNames) {
  EXPECT_EQ(DescribeAnswer("3 E=5 S=40"),
            "   Effect\n"
            "      Effect = Spinning plane (5)\n"
            "      Milliseconds per step = 40\n");
}

/*!
 * Test that a value counted from 1, the action, is named from there.
 */
TEST(DescribeAnswerTest, NamesAValueCountedFromItsMinimum) {
  EXPECT_EQ(DescribeAnswer("1 A=2"),
            "   Action\n"
            "      Action = Stop (2)\n");
}

/*!
 * Test that an error of an option within an answer is read into its name and
 * the option, before the values that follow it.
 */
TEST(DescribeAnswerTest, ReadsAnErrorOfAnOption) {
  EXPECT_EQ(DescribeAnswer("3 Error=4:E E=0 S=40"),
            "   Effect\n"
            "      Error = Out of range (4)\n"
            "      Option = E\n"
            "      Effect = Sine wave (0)\n"
            "      Milliseconds per step = 40\n");
}

/*!
 * Test that a line of an error alone, of a line that names no message, is
 * read into the error.
 */
TEST(DescribeAnswerTest, ReadsALineOfAnErrorAlone) {
  EXPECT_EQ(DescribeAnswer("Error=2"), "   Error = Unknown message (2)\n");
}

/*!
 * Test that each code docs/serial-commands.md gives an error has its name.
 */
TEST(DescribeAnswerTest, NamesEachErrorOfTheFirmware) {
  EXPECT_EQ(DescribeAnswer("Error=1"), "   Error = Line too long (1)\n");
  EXPECT_EQ(DescribeAnswer("Error=2"), "   Error = Unknown message (2)\n");
  EXPECT_EQ(DescribeAnswer("Error=3"), "   Error = Unknown option (3)\n");
  EXPECT_EQ(DescribeAnswer("Error=4"), "   Error = Out of range (4)\n");
  EXPECT_EQ(DescribeAnswer("Error=5"), "   Error = No digit (5)\n");
}

/*!
 * Test that an error of a code the firmware has none of is kept as its
 * number.
 */
TEST(DescribeAnswerTest, KeepsAnErrorOfAnUnknownCode) {
  EXPECT_EQ(DescribeAnswer("Error=9"), "   Error = 9\n");
}

/*!
 * Test that the value of a text runs to the end of the line, with the spaces
 * in it.
 */
TEST(DescribeAnswerTest, ReadsATextToTheEndOfTheLine) {
  EXPECT_EQ(DescribeAnswer("5 K=2 S=80 T=Hello world"),
            "   Text\n"
            "      Kind = Circling (2)\n"
            "      Milliseconds per step = 80\n"
            "      Text = Hello world\n");
}

/*!
 * Test that a text that is not the last value of its answer, the version of
 * message 8, ends at its space, as only the last runs to the end of the line.
 */
TEST(DescribeAnswerTest, EndsATextBeforeTheLastAtItsSpace) {
  EXPECT_EQ(DescribeAnswer("8 V=0.3.0 U=5 F=0"),
            "   Status\n"
            "      Version = 0.3.0\n"
            "      Seconds running = 5\n"
            "      Bytes free = 0\n");
}

/*!
 * Test that a value beyond the names of its option is kept as its number.
 */
TEST(DescribeAnswerTest, KeepsAValueBeyondTheNames) {
  EXPECT_EQ(DescribeAnswer("3 E=200 S=40"),
            "   Effect\n"
            "      Effect = 200\n"
            "      Milliseconds per step = 40\n");
}

/*!
 * Test that a letter the message has no option of is kept as it came.
 */
TEST(DescribeAnswerTest, KeepsALetterTheMessageLacks) {
  EXPECT_EQ(DescribeAnswer("2 B=100 Q=1"),
            "   Brightness\n"
            "      Brightness = 100\n"
            "      Q=1\n");
}

/*!
 * Test that a line that starts with no number of a message is no answer.
 */
TEST(DescribeAnswerTest, ReadsNoAnswerOfANumberWithoutAMessage) {
  EXPECT_EQ(DescribeAnswer("9 B=1"), "");
  EXPECT_EQ(DescribeAnswer("300 B=1"), "");
}

/*!
 * Test that a line of text, without a number in front, is no answer.
 */
TEST(DescribeAnswerTest, ReadsNoAnswerOfText) {
  EXPECT_EQ(DescribeAnswer("hello"), "");
  EXPECT_EQ(DescribeAnswer(""), "");
}

/*!
 * Test that a number of a message without a value is no answer.
 */
TEST(DescribeAnswerTest, ReadsNoAnswerWithoutAValue) {
  EXPECT_EQ(DescribeAnswer("2"), "");
  EXPECT_EQ(DescribeAnswer("2 hello"), "");
}

}  // namespace
}  // namespace control
