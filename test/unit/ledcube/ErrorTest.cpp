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

TEST(ErrorTest, NamesItsGroupLedcube) { EXPECT_STREQ(kErrorGroup, "ledcube"); }

TEST(ErrorTest, PutsACodeIntoItsGroup) {
  utl::Error const error{Error::kWrongState};

  EXPECT_EQ(error.group(), utl::ErrorGroup{kErrorGroup});
  EXPECT_EQ(error.code(), 1u);
}

TEST(ErrorTest, TellsItsCodesApart) {
  utl::Error const out_of_range{Error::kOutOfRange};
  utl::Error const wrong_state{Error::kWrongState};

  EXPECT_NE(out_of_range, wrong_state);
}

TEST(ErrorTest, MakesAStatusThatIsNotOk) {
  utl::Status const status{Error::kOutOfRange};

  EXPECT_FALSE(status.IsOk());
  EXPECT_EQ(status, Error::kOutOfRange);
}

}  // namespace
}  // namespace ledcube
