// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later
//
// OE at D10, where the examples have RCLK: each latch would switch the cube on
// and off as well.
//
// Expected: OE takes a pin of its own

#include "ledcube/LedCube.h"
#include "ledcube/hardware/Atmega328pTimer1Oe.h"

void Case() {
  ledcube::LedCube<11, 13, 10, ledcube::Atmega328pTimer1Oe<10>> cube;
  cube.Update();
}
