// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later
//
// An animation whose Draw() may change it, which Step() alone may.
//
// Expected: Player: each animation has Step\(\), Draw\(Frame&\) const,
// IsDone\(\) const and GetMillisecondsPerStep\(\) const

#include <stdint.h>

#include "ledcube/Frame.h"
#include "ledcube/animation/Player.h"

struct DrawingChanges {
  void Step() {}
  void Draw(ledcube::Frame& /*frame*/) {}
  bool IsDone() const { return false; }
  uint16_t GetMillisecondsPerStep() const { return 10u; }
};

void Case() { ledcube::Player<DrawingChanges> const player{}; }
