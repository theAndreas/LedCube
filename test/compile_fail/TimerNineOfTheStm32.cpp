// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later
//
// TIM9 of an STM32, which the library does not take, though a chip may have it.
//
// Expected: the timer is one of TIM1 to TIM5 that the chip has

#include "ledcube/LedCube.h"
#include "ledcube/hardware/Timer.h"
#include "ledcube/platform/stm32/Stm32LayerClock.h"

void Case() {
  using Timer = ledcube::Timer<9, ledcube::internal::Stm32LayerClock<9>>;
  ledcube::LedCube<11, 13, 10, Timer> cube;
  cube.Begin();
}
