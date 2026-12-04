// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later
//
// An animation whose Draw() takes a copy of the frame, on which it would draw
// what no one sees.
//
// Expected: Player: each animation has Step\(\), Draw\(Frame&\) const,
// IsDone\(\) const and GetMillisecondsPerStep\(\) const

#include <stdint.h>

#include "ledcube/Frame.h"
#include "ledcube/animation/Player.h"

struct DrawingOnACopy {
  void Step() {}
  void Draw(ledcube::Frame /*frame*/) const {}
  bool IsDone() const { return false; }
  uint16_t GetMillisecondsPerStep() const { return 10u; }
};

void Case() { ledcube::Player<DrawingOnACopy> const player{}; }
