// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later
//
// What the tests of test/unit/ledcube/text/ring_test.cpp share.

#ifndef LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_TEXT_RING_FIXTURE_H_
#define LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_TEXT_RING_FIXTURE_H_

#include <gtest/gtest.h>
#include <stdint.h>

#include <ostream>
#include <string>

namespace ledcube::internal {

// An index of the ring's track and the column it lies at.
struct RingCase {
  char const* name;
  uint8_t index;
  uint8_t x;
  uint8_t y;
};

inline void PrintTo(RingCase const& sample, std::ostream* out) {
  *out << sample.name;
}

inline std::string NameOfRing(::testing::TestParamInfo<RingCase> const& info) {
  return info.param.name;
}

class ColumnOnRingTest : public ::testing::TestWithParam<RingCase> {};

}  // namespace ledcube::internal

#endif  // LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_TEXT_RING_FIXTURE_H_
