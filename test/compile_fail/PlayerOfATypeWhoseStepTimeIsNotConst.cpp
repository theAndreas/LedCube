// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later
//
// An animation whose GetMillisecondsPerStep() may change it, which Step()
// alone may.
//
// Expected: Player: each animation has Step\(\), Draw\(Frame&\) const,
// IsDone\(\) const and GetMillisecondsPerStep\(\) const

#include <stdint.h>

#include "ledcube/Frame.h"
#include "ledcube/animation/Player.h"

struct StepTimeChanges {
  void Step() {}
  void Draw(ledcube::Frame& /*frame*/) const {}
  bool IsDone() const { return false; }
  uint16_t GetMillisecondsPerStep() { return 10u; }
};

void Case() { ledcube::Player<StepTimeChanges> const player{}; }
