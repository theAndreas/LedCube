// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later
//
// An animation without GetMillisecondsPerStep(), which a Player cannot time.
//
// Expected: Player: each animation has Step\(\), Draw\(Frame&\) const,
// IsDone\(\) const and GetMillisecondsPerStep\(\) const

#include <stdint.h>

#include "ledcube/Frame.h"
#include "ledcube/animation/Player.h"

struct WithoutATimeToAStep {
  void Step() {}
  void Draw(ledcube::Frame& /*frame*/) const {}
  bool IsDone() const { return false; }
};

void Case() { ledcube::Player<WithoutATimeToAStep> const player{}; }
