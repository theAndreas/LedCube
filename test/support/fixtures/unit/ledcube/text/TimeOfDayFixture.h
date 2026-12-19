// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later
//
// What the tests of test/unit/ledcube/text/TimeOfDayTest.cpp share.

#ifndef LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_TEXT_TIMEOFDAYFIXTURE_H_
#define LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_TEXT_TIMEOFDAYFIXTURE_H_

#include <gtest/gtest.h>

#include <ostream>
#include <string>

#include "ledcube/text/TimeOfDay.h"

namespace ledcube {

// A time and whether it lies within the day.
struct WithinTheDayCase {
  char const* name;
  TimeOfDay time;
  bool expected;
};

// The case's name, which ctest shows: GoogleTest would print the struct's
// bytes, its pointer to the name among them, which differ from run to run.
inline void PrintTo(WithinTheDayCase const& sample, std::ostream* out) {
  *out << sample.name;
}

inline std::string NameOfWithinTheDay(
    ::testing::TestParamInfo<WithinTheDayCase> const& info) {
  return info.param.name;
}

class IsWithinTheDayTest : public ::testing::TestWithParam<WithinTheDayCase> {};

}  // namespace ledcube

#endif  // LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_TEXT_TIMEOFDAYFIXTURE_H_
