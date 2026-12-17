// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/math/sine.h"

#include <gtest/gtest.h>

#include "test/support/fixtures/unit/ledcube/math/sine_fixture.h"

namespace ledcube {
namespace {

/*!
 * Test that Sine() gives the sine of each eighth of a turn, and of the steps
 * beside a quarter, a half and the end of the turn, where the table of a
 * quarter wave is mirrored for the other quarters.
 */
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
    NameOfAngle);

/*!
 * Test that Cosine() gives the cosine of each quarter turn, an eighth and the
 * last step: the cosine is the sine a quarter turn further, which wraps around
 * past the end of the turn.
 */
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
                         NameOfAngle);

/*!
 * Test that ToCoordinate() scales both ends of the wave, one step inside each,
 * the middle that rounds up, and -128, which no Sine() gives, to a coordinate
 * of 0 to 7.
 */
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

/*!
 * Test that ToCoordinate() gives the greatest value where the compiler computes
 * it, and the least at run time.
 */
TEST(ToCoordinateTest, IsComputedWhenCompiling) {
  static_assert(ToCoordinate(127) == 7u, "the greatest, the far edge");
  EXPECT_EQ(ToCoordinate(-127), 0u);
}

}  // namespace
}  // namespace ledcube
