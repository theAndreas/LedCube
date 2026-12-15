// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later
//
// What the tests of test/unit/ledcube/math/Xorshift32Test.cpp share.

#ifndef LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_MATH_XORSHIFT32FIXTURE_H_
#define LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_MATH_XORSHIFT32FIXTURE_H_

#include <stdint.h>

namespace ledcube {

// A seed of 0 takes the state Marsaglia's paper, "Xorshift RNGs" (2003),
// starts from, 2463534242, whose first number it gives as 723471715.
constexpr uint32_t kSeedOfThePaper{0u};

}  // namespace ledcube

#endif  // LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_MATH_XORSHIFT32FIXTURE_H_
