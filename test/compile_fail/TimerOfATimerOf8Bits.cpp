// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later
//
// Timer2, which counts in 8 bits, too few for the 20000 cycles of a layer.
//
// Expected: the timer is one of 16 bits, Timer1, or Timer3 to Timer5

#include "ledcube/LedCube.h"
#include "ledcube/platform/avr/Timer.h"

void Case() {
  ledcube::LedCube<11, 13, 10, ledcube::Timer<2>> cube;
  cube.Begin();
}
