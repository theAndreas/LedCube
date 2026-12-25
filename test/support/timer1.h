// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later
//
// Timer1 of AtmegaTimer, which the timers of LedCube take, put back after a
// test.

#ifndef LEDCUBE_TEST_SUPPORT_TIMER1_H_
#define LEDCUBE_TEST_SUPPORT_TIMER1_H_

#include <AtmegaTimer.h>
#include <Utl.h>
#include <avr/io.h>
#include <stdint.h>
#include <utl/attributes.h>
#include <utl/bit.h>

#include "ledcube/hardware/layer_callbacks.h"

namespace ledcube {

// What a timer begun without a cube calls: nothing.
inline void DoNothing() {}

// The callbacks of a timer that a test begins without a cube.
inline internal::LayerCallbacks DoingNothing() {
  return internal::LayerCallbacks{&DoNothing, &DoNothing};
}

// The clock select of Timer1, CS12 to CS10: 0 stopped, 1 a count a cycle.
inline uint8_t ClockSelect() {
  return utl::Bit<uint8_t>::ReadBitGroup(TCCR1B, 0x07u, CS10);
}

// Whether Timer1 interrupts at its top, ICR1.
inline bool InterruptsAtTheTop() {
  return utl::Bit<uint8_t>::ReadBit(TIMSK1, ICIE1);
}

// Whether Timer1 interrupts at compare match B.
inline bool InterruptsAtCompareB() {
  return utl::Bit<uint8_t>::ReadBit(TIMSK1, OCIE1B);
}

/*
 * Stops Timer1, takes its callbacks and its compare, and clears its flags, its
 * count and SREG, so that the next test finds it as one before it left it
 * (testing.md TS-17). Its mode and its top stay as AtmegaTimer set them, as it
 * keeps them in its own state too and writes them only as it begins the timer
 * or changes its period. AtmegaTimer has no way back to a timer not begun: a
 * test that needs the timer begins it, as a sketch does, whether one before
 * did or not.
 */
inline void ResetTimer1() {
  atmega_timer::Timer1Ctc& timer{atmega_timer::timer1_ctc};
  utl::Discard(timer.Stop());
  timer.DisableCompare<atmega_timer::Channel::kB>();
  timer.DetachInterrupt();
  TIMSK1 = 0u;
  TIFR1 = 0u;
  OCR1A = 0u;
  OCR1B = 0u;
  TCNT1 = 0u;
  SREG = 0u;
}

}  // namespace ledcube

#endif  // LEDCUBE_TEST_SUPPORT_TIMER1_H_
