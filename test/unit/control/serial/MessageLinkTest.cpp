// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "extras/control/serial/MessageLink.h"

#include <gtest/gtest.h>
#include <stdint.h>

#include <optional>
#include <string>

#include "test/support/fixtures/unit/control/serial/MessageLinkFixture.h"

namespace control {
namespace {

/*!
 * Test that nothing is sent until 2 s after the port was opened, as the board
 * resets then and its bootloader would take the line, and the line at 2 s.
 */
TEST(MessageLinkTest, WaitsForTheBoardToStart) {
  MessageLink link{1000u};
  link.Queue(Typed("2"));

  EXPECT_EQ(link.TakeBytes(2999u), "");

  EXPECT_EQ(link.TakeBytes(3000u), "2\n");
}

/*!
 * Test that the start is waited for right where the clock overflows within it.
 */
TEST(MessageLinkTest, WaitsForTheStartAcrossTheOverflowOfTheClock) {
  MessageLink link{UINT32_MAX - 999u};
  link.Queue(Typed("2"));

  EXPECT_EQ(link.TakeBytes(999u), "");

  EXPECT_EQ(link.TakeBytes(1000u), "2\n");
}

/*!
 * Test that a link with nothing to send gives no bytes and no exchange.
 */
TEST(MessageLinkTest, IsIdleWithoutAMessage) {
  MessageLink link{Started()};

  EXPECT_TRUE(link.IsIdle());
  EXPECT_EQ(link.TakeBytes(kStarted), "");
  EXPECT_FALSE(link.TakeExchange(kStarted).has_value());
}

/*!
 * Test that an answer comes back without its CR LF, with the message it
 * answers, and leaves the link idle.
 */
TEST(MessageLinkTest, GivesTheAnswerWithItsMessage) {
  MessageLink link{Started()};
  link.Queue(Typed("2 -B7"));
  ASSERT_EQ(link.TakeBytes(kStarted), "2 -B7\n");
  EXPECT_FALSE(link.IsIdle());

  link.Receive("2 B=7\r\n");
  std::optional<Exchange> const exchange{link.TakeExchange(kStarted + 5u)};

  ASSERT_TRUE(exchange.has_value());
  EXPECT_EQ(exchange->request.line, "2 -B7");
  EXPECT_TRUE(exchange->request.typed);
  EXPECT_EQ(exchange->answer, "2 B=7");
  EXPECT_TRUE(link.IsIdle());
}

/*!
 * Test that an answer is given once whole, though the port hands it over in
 * parts, one of them between CR and LF.
 */
TEST(MessageLinkTest, PutsAnAnswerTogetherFromItsParts) {
  MessageLink link{Started()};
  link.Queue(Typed("2"));
  ASSERT_EQ(link.TakeBytes(kStarted), "2\n");

  link.Receive("2 B");
  link.Receive("=7\r");
  EXPECT_FALSE(link.TakeExchange(kStarted).has_value());

  link.Receive("\n");
  EXPECT_EQ(AnswerOf(link.TakeExchange(kStarted)), "2 B=7");
}

/*!
 * Test that a second message waits for the answer to the first, as the 64
 * bytes the board's port holds do not take two lines while it writes its
 * EEPROM.
 */
TEST(MessageLinkTest, SendsOneMessageAtATime) {
  MessageLink link{Started()};
  link.Queue(Typed("1"));
  link.Queue(Typed("2"));
  ASSERT_EQ(link.TakeBytes(kStarted), "1\n");

  EXPECT_EQ(link.TakeBytes(kStarted), "");

  link.Receive("1 R=1\r\n");
  ASSERT_TRUE(link.TakeExchange(kStarted).has_value());
  EXPECT_EQ(link.TakeBytes(kStarted), "2\n");
}

/*!
 * Test that a message not answered within 1 s comes back without an answer,
 * and the next is sent.
 */
TEST(MessageLinkTest, GivesAMessageUpThatIsNotAnswered) {
  MessageLink link{Started()};
  link.Queue(Typed("1"));
  link.Queue(Typed("2"));
  ASSERT_EQ(link.TakeBytes(kStarted), "1\n");

  EXPECT_FALSE(link.TakeExchange(kStarted + 999u).has_value());
  std::optional<Exchange> const exchange{link.TakeExchange(kStarted + 1000u)};

  ASSERT_TRUE(exchange.has_value());
  EXPECT_EQ(exchange->request.line, "1");
  EXPECT_FALSE(exchange->answer.has_value());
  EXPECT_EQ(link.TakeBytes(kStarted + 1000u), "2\n");
}

/*!
 * Test that what the board sends while no message waits is not taken for the
 * answer to the next.
 */
TEST(MessageLinkTest, DropsWhatNoMessageWaitsFor) {
  MessageLink link{Started()};
  link.Receive("1 R=1\r\n2 B");
  link.Queue(Typed("2"));
  ASSERT_EQ(link.TakeBytes(kStarted), "2\n");

  EXPECT_FALSE(link.TakeExchange(kStarted).has_value());

  link.Receive("2 B=7\r\n");
  EXPECT_EQ(AnswerOf(link.TakeExchange(kStarted)), "2 B=7");
}

/*!
 * Test that the bytes behind the end of an answer are not part of the next.
 */
TEST(MessageLinkTest, DropsWhatFollowsAnAnswer) {
  MessageLink link{Started()};
  link.Queue(Typed("1"));
  link.Queue(Typed("2"));
  ASSERT_EQ(link.TakeBytes(kStarted), "1\n");
  link.Receive("1 R=1\r\n???");
  ASSERT_EQ(AnswerOf(link.TakeExchange(kStarted)), "1 R=1");
  ASSERT_EQ(link.TakeBytes(kStarted), "2\n");

  link.Receive("2 B=7\r\n");

  EXPECT_EQ(AnswerOf(link.TakeExchange(kStarted)), "2 B=7");
}

/*!
 * Test that an answer that comes too late is not taken for that of the next
 * message, already sent, whose own answer follows.
 */
TEST(MessageLinkTest, SkipsTheAnswerOfAMessageGivenUp) {
  MessageLink link{Started()};
  link.Queue(Typed("1"));
  link.Queue(Typed("2"));
  ASSERT_EQ(link.TakeBytes(kStarted), "1\n");
  ASSERT_TRUE(link.TakeExchange(kStarted + 1000u).has_value());
  ASSERT_EQ(link.TakeBytes(kStarted + 1000u), "2\n");

  link.Receive("1 R=1\r\n");
  EXPECT_FALSE(link.TakeExchange(kStarted + 1010u).has_value());

  link.Receive("2 B=7\r\n");
  EXPECT_EQ(AnswerOf(link.TakeExchange(kStarted + 1020u)), "2 B=7");
}

/*!
 * Test that the rest of an answer cut by the end of its time is dropped, not
 * taken for the answer to the next message, as it no longer begins with a
 * number.
 */
TEST(MessageLinkTest, SkipsTheRestOfAnAnswerCutByItsTime) {
  MessageLink link{Started()};
  link.Queue(Typed("1"));
  link.Queue(Typed("2"));
  ASSERT_EQ(link.TakeBytes(kStarted), "1\n");
  link.Receive("1 R");
  ASSERT_TRUE(link.TakeExchange(kStarted + 1000u).has_value());
  ASSERT_EQ(link.TakeBytes(kStarted + 1000u), "2\n");

  link.Receive("=");
  link.Receive("1\r\n2 B=7\r\n");

  EXPECT_EQ(AnswerOf(link.TakeExchange(kStarted + 1010u)), "2 B=7");
}

/*!
 * Test that an error without the number of a message answers the one sent.
 */
TEST(MessageLinkTest, TakesAnErrorAsAnAnswer) {
  MessageLink link{Started()};
  link.Queue(Typed("9"));
  ASSERT_EQ(link.TakeBytes(kStarted), "9\n");

  link.Receive("Error=2\r\n");

  EXPECT_EQ(AnswerOf(link.TakeExchange(kStarted)), "Error=2");
}

/*!
 * Test that of a line longer than the 50 characters the firmware reads 51 are
 * sent, which it answers as too long as well, and that the whole line comes
 * back with the answer.
 */
TEST(MessageLinkTest, CutsALineTooLongForTheBoard) {
  MessageLink link{Started()};
  link.Queue(Typed(std::string(20000, '2')));

  EXPECT_EQ(link.TakeBytes(kStarted), std::string(51, '2') + "\n");

  link.Receive("Error=1\r\n");
  std::optional<Exchange> const exchange{link.TakeExchange(kStarted)};
  ASSERT_TRUE(exchange.has_value());
  EXPECT_EQ(exchange->request.line.size(), 20000u);
}

/*!
 * Test that the messages not yet done are given up in their order, the one
 * sent among them, each without an answer, until none is left.
 */
TEST(MessageLinkTest, GivesUpWhatIsNotDone) {
  MessageLink link{Started()};
  link.Queue(Typed("1"));
  link.Queue(Typed("2"));
  ASSERT_EQ(link.TakeBytes(kStarted), "1\n");

  std::optional<Exchange> const first{link.GiveUp()};
  std::optional<Exchange> const second{link.GiveUp()};

  ASSERT_TRUE(first.has_value());
  EXPECT_EQ(first->request.line, "1");
  EXPECT_FALSE(first->answer.has_value());
  ASSERT_TRUE(second.has_value());
  EXPECT_EQ(second->request.line, "2");
  EXPECT_FALSE(link.GiveUp().has_value());
}

/*!
 * Test that of a line with an LF in it only what stands before the LF is
 * sent, as the board would answer the rest as a message of its own.
 */
TEST(MessageLinkTest, SendsALineUpToAnLfInIt) {
  MessageLink link{Started()};

  link.Queue(Typed("2 -B7\n2 -B9"));

  EXPECT_EQ(link.TakeBytes(kStarted), "2 -B7\n");
}

}  // namespace
}  // namespace control
