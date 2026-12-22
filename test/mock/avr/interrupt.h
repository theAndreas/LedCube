// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

/*
 * avr-libc's interrupts, for the tests on the host: cli(), which a critical
 * section of ATOMIC_BLOCK holds the interrupts off with. It clears the I bit
 * of SREG, which the section puts back by restoring SREG.
 */

#ifndef LEDCUBE_TEST_MOCK_AVR_INTERRUPT_H_
#define LEDCUBE_TEST_MOCK_AVR_INTERRUPT_H_

#include <Utl.h>
#include <stdint.h>
#include <utl/bit.h>

#include "avr/io.h"

// The I bit of SREG.
constexpr uint8_t kInterruptsOn{utl::Bit<uint8_t>::ToMask(7u)};

// avr-libc's name, which util/atomic.h calls.
// NOLINTNEXTLINE(readability-identifier-naming)
inline void cli() { utl::Bit<uint8_t>::ClearBits(SREG, kInterruptsOn); }

/*
 * An interrupt as a function of C, which a test calls where the board would
 * take the interrupt: AtmegaTimer's of Timer1, at the top of its count and at
 * compare match B.
 */
// NOLINTNEXTLINE(cppcoreguidelines-macro-usage): avr-libc's macro
#define ISR(vector) extern "C" void vector()
extern "C" void TIMER1_CAPT_vect();   // NOLINT(readability-identifier-naming)
extern "C" void TIMER1_COMPB_vect();  // NOLINT(readability-identifier-naming)

#endif  // LEDCUBE_TEST_MOCK_AVR_INTERRUPT_H_
