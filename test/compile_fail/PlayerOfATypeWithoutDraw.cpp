// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later
//
// An animation without Draw(), which a Player cannot show.
//
// Expected: Player: each animation has Step\(\), Draw\(Frame&\) const,
// IsDone\(\) const and GetMillisecondsPerStep\(\) const

#include <stdint.h>

#include "ledcube/Frame.h"
#include "ledcube/animation/Player.h"

struct WithoutDraw {
  void Step() {}
  bool IsDone() const { return false; }
  uint16_t GetMillisecondsPerStep() const { return 10u; }
};

void Case() { ledcube::Player<WithoutDraw> const player{}; }
