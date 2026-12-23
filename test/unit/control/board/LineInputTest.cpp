// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "extras/control/board/LineInput.h"

#include <gtest/gtest.h>
#include <stdint.h>

#include "test/support/fixtures/unit/control/board/LineInputFixture.h"

namespace control {
namespace {

/*!
 * Test that the bytes come in their order, and -1 once all are read.
 */
TEST(LineInputTest, HandsOutItsBytesAndThenNone) {
  LineInput input{"2\n"};

  EXPECT_EQ(ReadOf(input, 4), (Received{'2', '\n', -1, -1}));
}

/*!
 * Test that the bytes of a letter beyond ASCII, 0xC3 and 0x84 of an A with
 * two dots, are positive, as a negative one says that nothing is there.
 */
TEST(LineInputTest, HandsOutAByteBeyondAsciiAsPositive) {
  LineInput input{"\xC3\x84"};

  EXPECT_EQ(ReadOf(input, 3), (Received{0xC3, 0x84, -1}));
}

/*!
 * Test that a peek gives the next byte and leaves it to be read.
 */
TEST(LineInputTest, LeavesAByteItPeeksAt) {
  LineInput input{"ab"};

  EXPECT_EQ(input.peek(), 'a');

  EXPECT_EQ(input.read(), 'a');
}

/*!
 * Test that the bytes available fall with each read, to none.
 */
TEST(LineInputTest, CountsTheBytesLeft) {
  LineInput input{"a"};
  ASSERT_EQ(input.available(), 1);

  input.read();

  EXPECT_EQ(input.available(), 0);
}

/*!
 * Test that nothing is written to it, as the answers take a Print of their
 * own.
 */
TEST(LineInputTest, TakesNoByteWritten) {
  LineInput input{"a"};

  EXPECT_EQ(input.write(uint8_t{'b'}), 0u);

  EXPECT_EQ(input.available(), 1);
}

}  // namespace
}  // namespace control
