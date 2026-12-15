// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/math/sine.h"

#include <gtest/gtest.h>
#include <stdint.h>

#include <ostream>
#include <string>

namespace ledcube {
namespace {

// An angle in 256ths of a turn and its sine or cosine times 127, rounded.
struct AngleCase {
  char const* name;
  uint8_t angle;
  int8_t expected;
};

// The case's name, which ctest shows: GoogleTest would print the struct's
// bytes, its pointer to the name among them, which differ from run to run.
void PrintTo(AngleCase const& sample, std::ostream* out) {
  *out << sample.name;
}

std::string NameOf(::testing::TestParamInfo<AngleCase> const& info) {
  return info.param.name;
}

class SineTest : public ::testing::TestWithParam<AngleCase> {};

TEST_P(SineTest, ReturnsTheSineOfTheAngle) {
  AngleCase const& sample{GetParam()};

  EXPECT_EQ(Sine(sample.angle), sample.expected);
}

INSTANTIATE_TEST_SUITE_P(
    Angles, SineTest,
    ::testing::Values(AngleCase{"Zero", 0, 0}, AngleCase{"OneStep", 1, 3},
                      AngleCase{"AnEighth", 32, 90},
                      AngleCase{"OneStepBeforeAQuarter", 63, 127},
                      AngleCase{"AQuarter", 64, 127},
                      AngleCase{"OneStepBeyondAQuarter", 65, 127},
                      AngleCase{"ThreeEighths", 96, 90},
                      AngleCase{"OneStepBeforeAHalf", 127, 3},
                      AngleCase{"AHalf", 128, 0},
                      AngleCase{"OneStepBeyondAHalf", 129, -3},
                      AngleCase{"FiveEighths", 160, -90},
                      AngleCase{"ThreeQuarters", 192, -127},
                      AngleCase{"SevenEighths", 224, -90},
                      AngleCase{"TheLastStep", 255, -3}),
    NameOf);

class CosineTest : public ::testing::TestWithParam<AngleCase> {};

TEST_P(CosineTest, ReturnsTheCosineOfTheAngle) {
  AngleCase const& sample{GetParam()};

  EXPECT_EQ(Cosine(sample.angle), sample.expected);
}

INSTANTIATE_TEST_SUITE_P(Angles, CosineTest,
                         ::testing::Values(AngleCase{"Zero", 0, 127},
                                           AngleCase{"AnEighth", 32, 90},
                                           AngleCase{"AQuarter", 64, 0},
                                           AngleCase{"AHalf", 128, -127},
                                           AngleCase{"ThreeQuarters", 192, 0},
                                           AngleCase{"TheLastStep", 255, 127}),
                         NameOf);

struct CoordinateCase {
  char const* name;
  int8_t wave;
  uint8_t expected;
};

std::string NameOfCoordinate(
    ::testing::TestParamInfo<CoordinateCase> const& info) {
  return info.param.name;
}

class ToCoordinateTest : public ::testing::TestWithParam<CoordinateCase> {};

TEST_P(ToCoordinateTest, ScalesTheWaveToACoordinateRounded) {
  CoordinateCase const& sample{GetParam()};

  EXPECT_EQ(ToCoordinate(sample.wave), sample.expected);
}

// (wave + 127) * 7 / 254, rounded, a half up.
INSTANTIATE_TEST_SUITE_P(
    Waves, ToCoordinateTest,
    ::testing::Values(CoordinateCase{"TheLeast", -127, 0},
                      CoordinateCase{"OneAbove", -126, 0},
                      CoordinateCase{"BelowAThird", -54, 2},
                      CoordinateCase{"ZeroAHalfUp", 0, 4},
                      CoordinateCase{"AnEighthOn", 90, 6},
                      CoordinateCase{"OneBelow", 126, 7},
                      CoordinateCase{"TheGreatest", 127, 7},
                      CoordinateCase{"BeyondTheLeast", -128, 0}),
    NameOfCoordinate);

TEST(ToCoordinateTest, IsComputedWhenCompiling) {
  static_assert(ToCoordinate(127) == 7u, "the greatest, the far edge");
  EXPECT_EQ(ToCoordinate(-127), 0u);
}

}  // namespace
}  // namespace ledcube
