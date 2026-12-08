// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later
//
// The Status of Start() dropped: a cube that did not start shows nothing, so
// LEDCUBE_NODISCARD marks it, though a utl::Status alone does not warn.
//
// Expected: ignoring return

#include "ledcube/LedCube.h"

void Case() {
  ledcube::LedCube<13, 11, 12> cube;
  cube.Begin();
  cube.Start();
}
