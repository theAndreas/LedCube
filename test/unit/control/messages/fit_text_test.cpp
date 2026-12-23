// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "extras/control/messages/fit_text.h"

#include <gtest/gtest.h>

#include <string>

namespace control {
namespace {

/*!
 * Test that a text the message can carry stays as it is, its spaces and
 * umlauts among it.
 */
TEST(FitTextTest, KeepsATextThatFits) {
  EXPECT_EQ(FitText("Gr\xC3\xBC\xC3\x9F Gott 12"),
            "Gr\xC3\xBC\xC3\x9F Gott 12");
  EXPECT_EQ(FitText(""), "");
}

/*!
 * Test that a `-`, which would begin another option, is left out, so that
 * `Hi -K3` does not choose a kind.
 */
TEST(FitTextTest, LeavesOutWhatBeginsAnOption) {
  EXPECT_EQ(FitText("Hi -K3"), "Hi K3");
}

/*!
 * Test that an LF, which would end the line, is left out.
 */
TEST(FitTextTest, LeavesOutTheEndOfALine) {
  EXPECT_EQ(FitText("a\nb\x7F"), "ab");
}

/*!
 * Test that 46 bytes, what the line leaves behind `5 -T`, are kept, and the
 * 47th is cut.
 */
TEST(FitTextTest, CutsATextToTheLine) {
  EXPECT_EQ(FitText(std::string(46, 'a')), std::string(46, 'a'));
  EXPECT_EQ(FitText(std::string(47, 'a')), std::string(46, 'a'));
}

/*!
 * Test that a letter of two bytes, of which one would fit, is cut whole.
 */
TEST(FitTextTest, CutsNoLetterInTwo) {
  EXPECT_EQ(FitText(std::string(45, 'a') + "\xC3\x84"), std::string(45, 'a'));
}

}  // namespace
}  // namespace control
