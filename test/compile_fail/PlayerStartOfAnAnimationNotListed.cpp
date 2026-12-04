// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later
//
// Start() of an animation the Player was not given, which it has no place for.
//
// Expected: variant: the type is none of its alternatives

#include <stdint.h>

#include "ledcube/Frame.h"
#include "ledcube/animation/Player.h"

struct Listed {
  void Step() {}
  void Draw(ledcube::Frame& /*frame*/) const {}
  bool IsDone() const { return false; }
  uint16_t GetMillisecondsPerStep() const { return 10u; }
};

struct NotListed {
  void Step() {}
  void Draw(ledcube::Frame& /*frame*/) const {}
  bool IsDone() const { return false; }
  uint16_t GetMillisecondsPerStep() const { return 10u; }
};

void Case() {
  ledcube::Player<Listed> player{};
  player.Start<NotListed>();
}
