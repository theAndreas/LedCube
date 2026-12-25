// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later
//
// Reads back what the chain of 74HC595 at D11, D13 and D10 latched, for the
// tests that check it latch by latch.

#ifndef LEDCUBE_TEST_SUPPORT_CHAIN_H_
#define LEDCUBE_TEST_SUPPORT_CHAIN_H_

#include <stddef.h>

#include <cstddef>
#include <vector>

#include "Arduino.h"
#include "sim/Hc595Chain.h"

namespace ledcube {

// What the chain latched of the writes the mock holds, in order.
inline std::vector<sim::Bytes> Latched() {
  return sim::Hc595Chain<11, 13, 10>{mock_pins.writes}.latched();
}

/*
 * What the chain latched from the latch `before` on, in order. Of every write
 * the mock holds, as the chain latches again what it shifted in before.
 */
inline std::vector<sim::Bytes> LatchedFrom(size_t before) {
  std::vector<sim::Bytes> const latched{Latched()};
  // Parentheses: braces would take the two iterators as elements (T-3).
  return std::vector<sim::Bytes>(
      latched.begin() + static_cast<std::ptrdiff_t>(before), latched.end());
}

}  // namespace ledcube

#endif  // LEDCUBE_TEST_SUPPORT_CHAIN_H_
