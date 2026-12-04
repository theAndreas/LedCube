// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later
//
// An animation whose Draw() may change it, which Tick() alone may.
//
// Expected: Player: each animation has Tick\(uint32_t\) and Draw\(Frame&\)
// const

#include <stdint.h>

#include "ledcube/Frame.h"
#include "ledcube/animation/Player.h"

struct DrawingChanges {
  void Tick(uint32_t /*elapsed*/) {}
  void Draw(ledcube::Frame& /*frame*/) {}
};

void Case() { ledcube::Player<DrawingChanges> const player{}; }
