// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later
//
// What the library uses of avr-libc's <util/delay_basic.h>: a wait that takes
// no time on the host, but is recorded in mock_pins, with the writes before it.

#ifndef LEDCUBE_TEST_MOCK_UTIL_DELAY_BASIC_H_
#define LEDCUBE_TEST_MOCK_UTIL_DELAY_BASIC_H_

#include <stdint.h>

// Three cycles of the CPU a loop; 0 counts as 256. The name is avr-libc's,
// which the library calls, so the mock has to take it though it is reserved;
// the host's library has none of that name, or the tests would not link.
// NOLINTNEXTLINE(readability-identifier-naming,bugprone-reserved-identifier)
void _delay_loop_1(uint8_t count);

// Four cycles a loop; 0 counts as 65536. Named as _delay_loop_1().
// NOLINTNEXTLINE(readability-identifier-naming,bugprone-reserved-identifier)
void _delay_loop_2(uint16_t count);

#endif  // LEDCUBE_TEST_MOCK_UTIL_DELAY_BASIC_H_
