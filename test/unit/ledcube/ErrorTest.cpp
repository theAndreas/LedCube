// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/Error.h"

#include <Utl.h>
#include <gtest/gtest.h>
#include <utl/error.h>
#include <utl/error_group.h>
#include <utl/status.h>

namespace ledcube {
namespace {

/*!
 * Test that the name of the group, which an error prints before its code, is
 * "ledcube".
 */
TEST(ErrorTest, NamesItsGroupLedcube) { EXPECT_STREQ(kErrorGroup, "ledcube"); }

/*!
 * Test that kWrongState, the second code, makes an error of the group, with the
 * number 1 it keeps there.
 */
TEST(ErrorTest, PutsACodeIntoItsGroup) {
  utl::Error const error{Error::kWrongState};

  EXPECT_EQ(error.group(), utl::ErrorGroup{kErrorGroup});
  EXPECT_EQ(error.code(), 1u);
}

/*!
 * Test that the two codes of the group make errors that compare unequal.
 */
TEST(ErrorTest, TellsItsCodesApart) {
  utl::Error const out_of_range{Error::kOutOfRange};
  utl::Error const wrong_state{Error::kWrongState};

  EXPECT_NE(out_of_range, wrong_state);
}

/*!
 * Test that a code turned into a status, as a call that fails returns it, is
 * not Ok and compares equal to the code.
 */
TEST(ErrorTest, MakesAStatusThatIsNotOk) {
  utl::Status const status{Error::kOutOfRange};

  EXPECT_FALSE(status.IsOk());
  EXPECT_EQ(status, Error::kOutOfRange);
}

}  // namespace
}  // namespace ledcube
