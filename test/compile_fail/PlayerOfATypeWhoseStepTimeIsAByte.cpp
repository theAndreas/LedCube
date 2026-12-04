// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later
//
// An animation whose step takes a byte of milliseconds, at most 255, which
// converts without a word to the Player's uint16_t.
//
// Expected: Player: each animation has Step\(\), Draw\(Frame&\) const,
// IsDone\(\) const and GetMillisecondsPerStep\(\) const

#include <stdint.h>

#include "ledcube/Frame.h"
#include "ledcube/animation/Player.h"

struct ByteOfTime {
  void Step() {}
  void Draw(ledcube::Frame& /*frame*/) const {}
  bool IsDone() const { return false; }
  uint8_t GetMillisecondsPerStep() const { return 10u; }
};

void Case() { ledcube::Player<ByteOfTime> const player{}; }
