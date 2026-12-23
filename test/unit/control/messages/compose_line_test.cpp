// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "extras/control/messages/compose_line.h"

#include <gtest/gtest.h>

#include <vector>

namespace control {
namespace {

/*!
 * Test that a message without an option is its number alone, which asks for
 * its values.
 */
TEST(ComposeLineTest, WritesAMessageWithoutAnOptionAsItsNumber) {
  EXPECT_EQ(ComposeLine(8u, {}), "8");
}

/*!
 * Test that each option follows the number as a `-`, its letter and its
 * value, in the order given.
 */
TEST(ComposeLineTest, WritesEachOptionAfterTheNumber) {
  std::vector<ChosenOption> const options{{'E', "5"}, {'S', "40"}};

  EXPECT_EQ(ComposeLine(3u, options), "3 -E5 -S40");
}

/*!
 * Test that a text is written as it was typed, with its spaces.
 */
TEST(ComposeLineTest, WritesATextWithItsSpaces) {
  std::vector<ChosenOption> const options{{'T', "Hello world"}};

  EXPECT_EQ(ComposeLine(5u, options), "5 -THello world");
}

}  // namespace
}  // namespace control
