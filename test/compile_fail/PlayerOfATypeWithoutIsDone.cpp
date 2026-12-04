// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later
//
// An animation without IsDone(), which a Playlist cannot know the end of.
//
// Expected: Player: each animation has Step\(\), Draw\(Frame&\) const,
// IsDone\(\) const and GetMillisecondsPerStep\(\) const

#include <stdint.h>

#include "ledcube/Frame.h"
#include "ledcube/animation/Player.h"

struct WithoutIsDone {
  void Step() {}
  void Draw(ledcube::Frame& /*frame*/) const {}
  uint16_t GetMillisecondsPerStep() const { return 10u; }
};

void Case() { ledcube::Player<WithoutIsDone> const player{}; }
