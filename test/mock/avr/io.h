// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later
//
// avr-libc's registers of the ATmega328P that the library writes, for the
// tests on the host: a variable each, which a test sets and reads, where
// avr-libc makes each a macro of the byte at the register's address.

#ifndef LEDCUBE_TEST_MOCK_AVR_IO_H_
#define LEDCUBE_TEST_MOCK_AVR_IO_H_

#include <stdint.h>

// avr-libc's names, in capitals as its macros; globals, as test/.clang-tidy
// allows. Defined in io.cpp.
// NOLINTNEXTLINE(readability-identifier-naming)
extern uint8_t volatile DDRB;
// NOLINTNEXTLINE(readability-identifier-naming)
extern uint8_t volatile DDRC;
// NOLINTNEXTLINE(readability-identifier-naming)
extern uint8_t volatile DDRD;
// NOLINTNEXTLINE(readability-identifier-naming)
extern uint8_t volatile PORTB;
// NOLINTNEXTLINE(readability-identifier-naming)
extern uint8_t volatile PORTC;
// NOLINTNEXTLINE(readability-identifier-naming)
extern uint8_t volatile PORTD;

#endif  // LEDCUBE_TEST_MOCK_AVR_IO_H_
