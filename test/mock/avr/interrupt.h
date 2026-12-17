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

#endif  // LEDCUBE_TEST_MOCK_AVR_INTERRUPT_H_
