// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/math/Xorshift32.h"

#include <gtest/gtest.h>
#include <utl/xorshift32.h>

#include <type_traits>

namespace ledcube {
namespace {

/*!
 * Test that the generator is Utl's, whose tests hold its numbers, so that one a
 * sketch names either way is the one a Playlist takes.
 */
TEST(Xorshift32Test, IsTheGeneratorOfUtl) {
  static_assert(std::is_same_v<Xorshift32, utl::Xorshift32>);
}

}  // namespace
}  // namespace ledcube
