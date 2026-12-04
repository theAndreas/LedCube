// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later
//
// An animation without Tick(), which a Player cannot move on.
//
// Expected: Player: each animation has Tick\(uint32_t\) and Draw\(Frame&\)
// const

#include "ledcube/Frame.h"
#include "ledcube/animation/Player.h"

struct WithoutTick {
  void Draw(ledcube::Frame& /*frame*/) const {}
};

void Case() { ledcube::Player<WithoutTick> const player{}; }
