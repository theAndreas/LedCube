// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later
//
// avr-libc's registers of the ATmega328P that the library writes, for the
// tests on the host: a variable each, which a test sets and reads, where
// avr-libc makes each a macro of the byte at the register's address.

#ifndef LEDCUBE_TEST_MOCK_AVR_IO_H_
#define LEDCUBE_TEST_MOCK_AVR_IO_H_

#include <stdint.h>

// The clock of the Uno, which its build passes to every file; the host's
// build passes none, so the mock of the platform gives it here.
// NOLINTNEXTLINE(cppcoreguidelines-macro-usage,modernize-macro-to-enum)
#define F_CPU 16000000UL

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
// NOLINTNEXTLINE(readability-identifier-naming)
extern uint8_t volatile TCCR1A;
// NOLINTNEXTLINE(readability-identifier-naming)
extern uint8_t volatile TCCR1B;
// NOLINTNEXTLINE(readability-identifier-naming)
extern uint8_t volatile TIMSK1;
// NOLINTNEXTLINE(readability-identifier-naming)
extern uint16_t volatile OCR1A;
// NOLINTNEXTLINE(readability-identifier-naming)
extern uint16_t volatile TCNT1;

// The numbers of the bits in them, by avr-libc's names, as it defines them.
// NOLINTNEXTLINE(cppcoreguidelines-macro-usage,modernize-macro-to-enum)
#define CS11 1
// NOLINTNEXTLINE(cppcoreguidelines-macro-usage,modernize-macro-to-enum)
#define WGM12 3
// NOLINTNEXTLINE(cppcoreguidelines-macro-usage,modernize-macro-to-enum)
#define OCIE1A 1

#endif  // LEDCUBE_TEST_MOCK_AVR_IO_H_
