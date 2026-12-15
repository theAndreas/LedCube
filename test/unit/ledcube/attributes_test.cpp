// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/attributes.h"

#include <gtest/gtest.h>

#include "test/support/fixtures/unit/ledcube/attributes_fixture.h"

namespace ledcube {
namespace {

/*
 * Tests that Discard() drops the result and not the call. That it silences
 * the warning is checked by the build itself, with warnings as errors under
 * `make check`: before C++17 GCC warns through a cast to void.
 */
TEST(DiscardTest, LeavesTheCallItsEffect) {
  Sender sender;

  Discard(sender.Send());

  EXPECT_TRUE(sender.sent());
}

}  // namespace
}  // namespace ledcube
