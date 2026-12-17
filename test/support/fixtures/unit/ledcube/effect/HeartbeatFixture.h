// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later
//
// What the tests of test/unit/ledcube/effect/HeartbeatTest.cpp share.

#ifndef LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_EFFECT_HEARTBEATFIXTURE_H_
#define LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_EFFECT_HEARTBEATFIXTURE_H_

#include <gtest/gtest.h>
#include <stdint.h>

#include <string>

#include "ledcube/effect/Heartbeat.h"

namespace ledcube {

struct PictureCase {
  char const* name;
  uint8_t steps;
  // The row at y 2 and z 2, which tells the radius.
  uint8_t row;
};

inline std::string NameOf(::testing::TestParamInfo<PictureCase> const& info) {
  return info.param.name;
}

class HeartbeatPictureTest : public ::testing::TestWithParam<PictureCase> {};

inline void StepBy(Heartbeat& heart, uint8_t steps) {
  for (uint8_t i{0u}; i < steps; i++) {
    heart.Step();
  }
}

}  // namespace ledcube

#endif  // LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_EFFECT_HEARTBEATFIXTURE_H_
