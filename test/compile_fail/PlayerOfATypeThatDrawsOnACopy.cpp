// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later
//
// An animation whose Draw() takes a copy of the frame, on which it would draw
// what no one sees.
//
// Expected: Player: each animation has Tick\(uint32_t\) and Draw\(Frame&\)
// const

#include <stdint.h>

#include "ledcube/Frame.h"
#include "ledcube/animation/Player.h"

struct DrawingOnACopy {
  void Tick(uint32_t /*elapsed*/) {}
  void Draw(ledcube::Frame /*frame*/) const {}
};

void Case() { ledcube::Player<DrawingOnACopy> const player{}; }
