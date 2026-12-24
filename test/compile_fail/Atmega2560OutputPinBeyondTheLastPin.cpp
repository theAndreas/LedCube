// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later
//
// Pin 70, which an ATmega2560 board does not have: its last is 69, A15.
//
// Expected: Atmega2560OutputPin: the pins of an ATmega2560 board are 0 to 69

#include "ledcube/platform/avr/Atmega2560OutputPin.h"

void Case() { ledcube::internal::Atmega2560OutputPin<70>::Begin(); }
