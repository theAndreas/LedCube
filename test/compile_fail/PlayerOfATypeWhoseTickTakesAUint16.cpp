// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later
//
// An animation whose Tick() takes a uint16_t, whose time would wrap after
// 65 s, which no sketch build warns of.
//
// Expected: Player: each animation has Tick\(uint32_t\) and Draw\(Frame&\)
// const

#include <stdint.h>

#include "ledcube/Frame.h"
#include "ledcube/animation/Player.h"

struct NarrowTime {
  void Tick(uint16_t /*elapsed*/) {}
  void Draw(ledcube::Frame& /*frame*/) const {}
};

void Case() { ledcube::Player<NarrowTime> const player{}; }
