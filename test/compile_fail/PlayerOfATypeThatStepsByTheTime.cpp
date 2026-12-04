// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later
//
// An animation written to the contract before steps, whose Step() takes the
// time since its start: the Player steps it by its own time.
//
// Expected: Player: each animation has Step\(\), Draw\(Frame&\) const,
// IsDone\(\) const and GetMillisecondsPerStep\(\) const

#include <stdint.h>

#include "ledcube/Frame.h"
#include "ledcube/animation/Player.h"

struct SteppingByTheTime {
  void Step(uint32_t /*elapsed*/) {}
  void Draw(ledcube::Frame& /*frame*/) const {}
  bool IsDone() const { return false; }
  uint16_t GetMillisecondsPerStep() const { return 10u; }
};

void Case() { ledcube::Player<SteppingByTheTime> const player{}; }
