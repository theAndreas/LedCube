// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later
//
// What the tests of test/unit/control/messages/control_kind_test.cpp share.

#ifndef LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_CONTROL_MESSAGES_CONTROL_KIND_FIXTURE_H_
#define LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_CONTROL_MESSAGES_CONTROL_KIND_FIXTURE_H_

#include <gtest/gtest.h>
#include <stdint.h>

#include <ostream>
#include <string>

#include "extras/control/messages/control_kind.h"

namespace control {

// An option of a message, and the control that sets it.
struct KindCase {
  char const* name;
  uint8_t message;
  char letter;
  ControlKind kind;
};

inline void PrintTo(KindCase const& sample, std::ostream* out) {
  *out << sample.name;
}

inline std::string NameOfKindCase(
    ::testing::TestParamInfo<KindCase> const& info) {
  return info.param.name;
}

class ControlKindTest : public ::testing::TestWithParam<KindCase> {};

}  // namespace control

#endif  // LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_CONTROL_MESSAGES_CONTROL_KIND_FIXTURE_H_
