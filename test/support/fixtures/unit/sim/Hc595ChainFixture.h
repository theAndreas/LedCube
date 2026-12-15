// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later
//
// What the tests of test/unit/sim/Hc595ChainTest.cpp share.

#ifndef LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_SIM_HC595CHAINFIXTURE_H_
#define LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_SIM_HC595CHAINFIXTURE_H_

#include <stdint.h>

#include "Arduino.h"
#include "sim/Hc595Chain.h"

namespace ledcube::sim {

constexpr uint8_t kDataPin{11};
constexpr uint8_t kClockPin{13};
constexpr uint8_t kStoragePin{10};

using Chain = Hc595Chain<kDataPin, kClockPin, kStoragePin>;

// A rising and a falling edge of the clock: one bit shifted in.
inline void ClockPulse(Chain& chain) {
  chain.Apply(PinWrite{kClockPin, HIGH, OUTPUT});
  chain.Apply(PinWrite{kClockPin, LOW, OUTPUT});
}

inline void ClockPulses(Chain& chain, uint8_t count) {
  for (uint8_t i{0}; i < count; ++i) {
    ClockPulse(chain);
  }
}

}  // namespace ledcube::sim

#endif  // LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_SIM_HC595CHAINFIXTURE_H_
