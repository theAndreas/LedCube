// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later
//
// With the hardware SPI, OE at MISO, D12 on the Uno: the SPI makes MISO an
// input, so the cube would stay dark.
//
// Expected: OE takes a pin of its own

// NOLINTNEXTLINE(cppcoreguidelines-macro-usage): the switch under test
#define LEDCUBE_USE_SPI 1

#include "ledcube/LedCube.h"
#include "ledcube/hardware/Atmega328pTimer1Oe.h"

void Case() {
  ledcube::LedCube<11, 13, 10, ledcube::Atmega328pTimer1Oe<12>> cube;
  cube.Update();
}
