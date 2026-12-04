// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later
//
// StartAt() of a Player whose animation needs an argument to be made, which
// an index alone cannot give.
//
// Expected: Player: StartAt\(\) makes each animation by its default constructor

#include <stdint.h>

#include "ledcube/Frame.h"
#include "ledcube/animation/Player.h"

class Row {
 public:
  explicit Row(uint8_t voxels) : voxels_{voxels} {}
  void Step() {}
  void Draw(ledcube::Frame& frame) const {
    frame.SetVoxelsXFast(0, 0, voxels_);
  }
  bool IsDone() const { return false; }
  uint16_t GetMillisecondsPerStep() const { return 10u; }

 private:
  uint8_t voxels_;
};

void Case() {
  ledcube::Player<Row> player{};
  static_cast<void>(player.StartAt(0u));
}
