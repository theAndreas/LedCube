// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later
//
// What the tests of test/unit/control/serial/MessageLinkTest.cpp share.

#ifndef LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_CONTROL_SERIAL_MESSAGELINKFIXTURE_H_
#define LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_CONTROL_SERIAL_MESSAGELINKFIXTURE_H_

#include <stdint.h>

#include <optional>
#include <string>
#include <utility>

#include "extras/control/serial/MessageLink.h"

namespace control {

// A time at which the board of Started() has started.
constexpr uint32_t kStarted{10000u};

// A link whose port was opened long before kStarted.
inline MessageLink Started() { return MessageLink{0u}; }

inline Request Typed(std::string line) {
  return Request{std::move(line), true};
}

// The answer of `exchange`, or a text no board answers where there is none.
inline std::string AnswerOf(std::optional<Exchange> const& exchange) {
  if (!exchange.has_value()) {
    return "(no exchange)";
  }
  return exchange->answer.value_or("(no answer)");
}

}  // namespace control

#endif  // LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_CONTROL_SERIAL_MESSAGELINKFIXTURE_H_
