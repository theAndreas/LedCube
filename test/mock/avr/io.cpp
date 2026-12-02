// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "avr/io.h"

#include <stdint.h>

// Zero, as the ATmega328P's after a reset.
uint8_t volatile DDRB{0u};
uint8_t volatile DDRC{0u};
uint8_t volatile DDRD{0u};
uint8_t volatile PORTB{0u};
uint8_t volatile PORTC{0u};
uint8_t volatile PORTD{0u};
uint8_t volatile TCCR1A{0u};
uint8_t volatile TCCR1B{0u};
uint8_t volatile TIMSK1{0u};
uint16_t volatile OCR1A{0u};
uint16_t volatile TCNT1{0u};
