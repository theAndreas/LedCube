// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later
//
// An animation without Draw(), which a Player cannot show.
//
// Expected: Player: each animation has Tick\(uint32_t\) and Draw\(Frame&\)
// const

#include <stdint.h>

#include "ledcube/animation/Player.h"

struct WithoutDraw {
  void Tick(uint32_t /*elapsed*/) {}
};

void Case() { ledcube::Player<WithoutDraw> const player{}; }
