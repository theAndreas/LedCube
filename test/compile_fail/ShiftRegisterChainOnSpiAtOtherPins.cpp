// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later
//
// With the hardware SPI, a chain whose SER and SRCLK are not at MOSI and SCK:
// the bus would shift into pins the chain is not wired to.
//
// Expected: with LEDCUBE_USE_SPI, SER is at MOSI and SRCLK at SCK

// NOLINTNEXTLINE(cppcoreguidelines-macro-usage): the switch under test
#define LEDCUBE_USE_SPI 1

#include "ledcube/hardware/ShiftRegisterChain.h"

void Case() { ledcube::internal::ShiftRegisterChain<13, 11, 10>::Begin(); }
