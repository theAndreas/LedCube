// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later
//
// What the tests of test/unit/ledcube/effect/AnalogClockTest.cpp share.

#ifndef LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_EFFECT_ANALOGCLOCKFIXTURE_H_
#define LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_EFFECT_ANALOGCLOCKFIXTURE_H_

#include <gtest/gtest.h>
#include <stdint.h>

#include <ostream>
#include <string>

#include "ledcube/Frame.h"
#include "ledcube/effect/AnalogClock.h"
#include "ledcube/text/TimeOfDay.h"
#include "test/support/frames.h"

namespace ledcube {

// The face `clock` draws on a frame dark at first.
inline FacePicture FaceDrawnBy(AnalogClock const& clock) {
  Frame frame;
  clock.Draw(frame);
  return FrontFaceOf(frame);
}

// An hour on the hour and the face the clock shows then.
struct HourCase {
  char const* name;
  uint8_t hours;
  FacePicture expected;
};

inline void PrintTo(HourCase const& sample, std::ostream* out) {
  *out << sample.name;
}

inline std::string NameOfHour(::testing::TestParamInfo<HourCase> const& info) {
  return info.param.name;
}

class AnalogClockHourTest : public ::testing::TestWithParam<HourCase> {};

// A time and the angle of a hand at it, in 256ths of a turn.
struct AngleOfTimeCase {
  char const* name;
  TimeOfDay time;
  uint8_t expected;
};

// The case's name, which ctest shows: GoogleTest would print the struct's
// bytes, its pointer to the name among them, which differ from run to run.
inline void PrintTo(AngleOfTimeCase const& sample, std::ostream* out) {
  *out << sample.name;
}

inline std::string NameOfAngleOfTime(
    ::testing::TestParamInfo<AngleOfTimeCase> const& info) {
  return info.param.name;
}

class HourAngleOfTest : public ::testing::TestWithParam<AngleOfTimeCase> {};

class MinuteAngleOfTest : public ::testing::TestWithParam<AngleOfTimeCase> {};

// A time beyond the day.
struct BeyondTheDayCase {
  char const* name;
  TimeOfDay time;
};

inline void PrintTo(BeyondTheDayCase const& sample, std::ostream* out) {
  *out << sample.name;
}

inline std::string NameOfBeyondTheDay(
    ::testing::TestParamInfo<BeyondTheDayCase> const& info) {
  return info.param.name;
}

class AnalogClockBeyondTheDayTest
    : public ::testing::TestWithParam<BeyondTheDayCase> {};

}  // namespace ledcube

#endif  // LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_EFFECT_ANALOGCLOCKFIXTURE_H_
