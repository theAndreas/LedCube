// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later
//
// An animation whose IsDone() gives a number, which converts to the bool the
// Player asks for without a word, as a count of steps that is no answer.
//
// Expected: Player: each animation has Step\(\), Draw\(Frame&\) const,
// IsDone\(\) const and GetMillisecondsPerStep\(\) const

#include <stdint.h>

#include "ledcube/Frame.h"
#include "ledcube/animation/Player.h"

struct DoneAsANumber {
  void Step() {}
  void Draw(ledcube::Frame& /*frame*/) const {}
  int IsDone() const { return 0; }
  uint16_t GetMillisecondsPerStep() const { return 10u; }
};

void Case() { ledcube::Player<DoneAsANumber> const player{}; }
