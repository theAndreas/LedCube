// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later
//
// SetBrightness() of a cube that has no timer to light its layers late: it
// could only ever show them at the full brightness.
//
// Expected: needs a timer that dims

#include "ledcube/LedCube.h"

void Case() {
  ledcube::LedCube<11, 13, 10> cube;
  cube.SetBrightness(8u);
}
