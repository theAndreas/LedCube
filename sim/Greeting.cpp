// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "sim/Greeting.h"

#include <stdint.h>

#include "Arduino.h"

namespace ledcube::sim {

namespace {

constexpr uint16_t kMillisecondsPerColumn{80u};

}  // namespace

Greeting::Greeting() : text_{F("Hello, cube"), kMillisecondsPerColumn} {}

}  // namespace ledcube::sim
