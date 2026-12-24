// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later
//
// Pin 20, which an ATmega328P board does not have as a digital pin: A6 of the
// Nano is an analog input alone.
//
// Expected: Atmega328pOutputPin: the pins of an ATmega328P board are 0 to 19

#include "ledcube/platform/avr/Atmega328pOutputPin.h"

void Case() { ledcube::internal::Atmega328pOutputPin<20>::Begin(); }
