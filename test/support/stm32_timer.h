// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later
//
// The timers of an STM32 that the clock of the layers takes there, put back
// after a test.

#ifndef LEDCUBE_TEST_SUPPORT_STM32_TIMER_H_
#define LEDCUBE_TEST_SUPPORT_STM32_TIMER_H_

#include <HardwareTimer.h>

namespace ledcube {

/*
 * Stops the timer `Clock` drives and turns its compare off, so that the next
 * test finds it as one before it left it (testing.md TS-17). What it calls
 * stays, as the core has a timer set up once: a test begins it anew. Pre: a
 * test has begun the clock.
 */
template <typename Clock>
void ResetStm32Timer(TIM_TypeDef& timer) {
  Clock::StopLightingLate();
  Clock::Stop();
  timer.CNT = 0u;
  timer.CCR1 = 0u;
  timer.update_flag = false;
  timer.compare_flag = false;
}

}  // namespace ledcube

#endif  // LEDCUBE_TEST_SUPPORT_STM32_TIMER_H_
