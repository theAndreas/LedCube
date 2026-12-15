// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later
//
// What the tests of test/unit/ledcube/animation/traits_test.cpp share.

#ifndef LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_ANIMATION_TRAITS_FIXTURE_H_
#define LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_ANIMATION_TRAITS_FIXTURE_H_

#include <stdint.h>

namespace ledcube::internal {

struct Plain {
  uint8_t value;
};

// Made only of a value, never of nothing.
struct Bound {
  Bound() = delete;
  uint8_t value;
};

}  // namespace ledcube::internal

#endif  // LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_ANIMATION_TRAITS_FIXTURE_H_
