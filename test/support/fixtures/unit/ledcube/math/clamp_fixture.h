// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later
//
// What the tests of test/unit/ledcube/math/clamp_test.cpp share.

#ifndef LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_MATH_CLAMP_FIXTURE_H_
#define LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_MATH_CLAMP_FIXTURE_H_

#include <gtest/gtest.h>
#include <stdint.h>

namespace ledcube::internal {

// The types that behave otherwise: unsigned and signed, of the least width,
// the fast type of 16 bits the swarm clamps, and the widest, uint32_t.
using ClampTypes = ::testing::Types<uint8_t, int8_t, uint32_t, int_fast16_t>;

template <typename Value>
class ClampTest : public ::testing::Test {};

}  // namespace ledcube::internal

#endif  // LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_MATH_CLAMP_FIXTURE_H_
