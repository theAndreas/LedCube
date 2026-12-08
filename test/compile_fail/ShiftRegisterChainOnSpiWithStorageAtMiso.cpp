// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later
//
// With the hardware SPI, RCLK at MISO, D12 on the Uno, as the old wiring had
// it: the SPI makes MISO an input, so the chain would never latch.
//
// Expected: with LEDCUBE_USE_SPI, RCLK is not at MISO

// NOLINTNEXTLINE(cppcoreguidelines-macro-usage): the switch under test
#define LEDCUBE_USE_SPI 1

#include "ledcube/hardware/ShiftRegisterChain.h"

void Case() { ledcube::internal::ShiftRegisterChain<11, 13, 12>::Begin(); }
