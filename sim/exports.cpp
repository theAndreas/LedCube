// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "sim/exports.h"

#include <stdint.h>

#include "ledcube/effect/random.h"
#include "sim/ShowRunner.h"
#include "sim/rows.h"

namespace ledcube::sim {

namespace {

// The one show the browser drives; made at the first call, as JavaScript
// calls in no order the compiler could know.
ShowRunner& Runner() {
  static ShowRunner runner;
  return runner;
}

}  // namespace

extern "C" {

void SimulatorSeed(uint32_t seed) { SeedEffects(seed); }

void SimulatorBegin() {
  Runner() = ShowRunner{};
  Runner().Begin();
}

void SimulatorAdvance(uint32_t milliseconds) { Runner().Advance(milliseconds); }

uint32_t SimulatorNow() { return Runner().now(); }

uint8_t const* SimulatorLook() {
  // Kept for JavaScript to read from the WebAssembly's memory after the call.
  static Rows looked{};
  looked = ToRows(Runner().Look());
  return looked.data();
}

}  // extern "C"

}  // namespace ledcube::sim
