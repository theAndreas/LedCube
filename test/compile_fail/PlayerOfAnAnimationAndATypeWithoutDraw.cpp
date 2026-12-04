// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later
//
// An animation and, after it, a type without Draw(): each is checked, not the
// first alone.
//
// Expected: Player: each animation has Tick\(uint32_t\) and Draw\(Frame&\)
// const

#include <stdint.h>

#include "ledcube/Frame.h"
#include "ledcube/animation/Player.h"

struct Complete {
  void Tick(uint32_t /*elapsed*/) {}
  void Draw(ledcube::Frame& /*frame*/) const {}
};

struct WithoutDraw {
  void Tick(uint32_t /*elapsed*/) {}
};

void Case() { ledcube::Player<Complete, WithoutDraw> const player{}; }
