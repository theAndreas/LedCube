// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

/*
 * The simulator as the browser calls it (roadmap.md V-2): C functions, which
 * Emscripten exports from the WebAssembly as `_SimulatorBegin` and so on. They
 * drive one ShowRunner, which JavaScript advances from requestAnimationFrame by
 * the time that passed; as nothing in the library blocks, no call waits.
 */

#ifndef LEDCUBE_SIM_EXPORTS_H_
#define LEDCUBE_SIM_EXPORTS_H_

#include <stdint.h>

namespace ledcube::sim {

extern "C" {

// Seeds the chance of the effects, as SeedEffects(): called before
// SimulatorBegin(), so that the show differs from one start to the next.
void SimulatorSeed(uint32_t seed);

// Starts the show over: a new cube, begun and started, dark, at the time 0.
void SimulatorBegin();

// Runs the show on by `milliseconds`, as ShowRunner::Advance().
void SimulatorAdvance(uint32_t milliseconds);

// Returns the milliseconds the show has run.
uint32_t SimulatorNow();

// Looks at the cube: returns what it lit since the last look, as the 64 rows
// of ToRows(), valid until the next look.
uint8_t const* SimulatorLook();

}  // extern "C"

}  // namespace ledcube::sim

#endif  // LEDCUBE_SIM_EXPORTS_H_
