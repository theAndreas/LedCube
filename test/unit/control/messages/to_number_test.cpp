// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "extras/control/messages/to_number.h"

#include <gtest/gtest.h>

#include <optional>

namespace control {
namespace {

/*!
 * Test that the least and the greatest number of 16 bits are read.
 */
TEST(ToNumberTest, ReadsANumberOf16Bits) {
  EXPECT_EQ(ToNumber("0"), 0u);
  EXPECT_EQ(ToNumber("65535"), 65535u);
}

/*!
 * Test that a number beyond 16 bits, a text and a number with more behind it
 * are none.
 */
TEST(ToNumberTest, ReadsNoNumberOfAnythingElse) {
  EXPECT_EQ(ToNumber("65536"), std::nullopt);
  EXPECT_EQ(ToNumber("-1"), std::nullopt);
  EXPECT_EQ(ToNumber("7a"), std::nullopt);
  EXPECT_EQ(ToNumber("hello"), std::nullopt);
  EXPECT_EQ(ToNumber(""), std::nullopt);
}

}  // namespace
}  // namespace control
