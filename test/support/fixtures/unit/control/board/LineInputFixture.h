// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later
//
// What the tests of test/unit/control/board/LineInputTest.cpp share.

#ifndef LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_CONTROL_BOARD_LINEINPUTFIXTURE_H_
#define LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_CONTROL_BOARD_LINEINPUTFIXTURE_H_

#include <vector>

#include "extras/control/board/LineInput.h"

namespace control {

using Received = std::vector<int>;

// What `count` reads of `input` return, in their order.
inline Received ReadOf(LineInput& input, int count) {
  Received received;
  for (int i{0}; i < count; ++i) {
    received.push_back(input.read());
  }
  return received;
}

}  // namespace control

#endif  // LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_CONTROL_BOARD_LINEINPUTFIXTURE_H_
