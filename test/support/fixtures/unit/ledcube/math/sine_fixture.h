// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later
//
// What the tests of test/unit/ledcube/math/sine_test.cpp share.

#ifndef LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_MATH_SINE_FIXTURE_H_
#define LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_MATH_SINE_FIXTURE_H_

#include <gtest/gtest.h>
#include <stdint.h>

#include <ostream>
#include <string>

namespace ledcube {

// An angle in 256ths of a turn and its sine or cosine times 127, rounded.
struct AngleCase {
  char const* name;
  uint8_t angle;
  int8_t expected;
};

// The case's name, which ctest shows: GoogleTest would print the struct's
// bytes, its pointer to the name among them, which differ from run to run.
inline void PrintTo(AngleCase const& sample, std::ostream* out) {
  *out << sample.name;
}

inline std::string NameOfAngle(
    ::testing::TestParamInfo<AngleCase> const& info) {
  return info.param.name;
}

class SineTest : public ::testing::TestWithParam<AngleCase> {};

class CosineTest : public ::testing::TestWithParam<AngleCase> {};

struct CoordinateCase {
  char const* name;
  int8_t wave;
  uint8_t expected;
};

inline std::string NameOfCoordinate(
    ::testing::TestParamInfo<CoordinateCase> const& info) {
  return info.param.name;
}

class ToCoordinateTest : public ::testing::TestWithParam<CoordinateCase> {};

// A value of Sine() on a circle of a diameter, and its coordinate.
struct CircleCase {
  char const* name;
  int8_t wave;
  uint8_t diameter;
  uint8_t expected;
};

inline std::string NameOfCircleCase(
    ::testing::TestParamInfo<CircleCase> const& info) {
  return info.param.name;
}

class ToCoordinateOnACircleTest : public ::testing::TestWithParam<CircleCase> {
};

}  // namespace ledcube

#endif  // LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_MATH_SINE_FIXTURE_H_
