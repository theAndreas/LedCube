// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later
//
// What the tests of test/component/AnimationTest.cpp share.

#ifndef LEDCUBE_TEST_SUPPORT_FIXTURES_COMPONENT_ANIMATIONFIXTURE_H_
#define LEDCUBE_TEST_SUPPORT_FIXTURES_COMPONENT_ANIMATIONFIXTURE_H_

#include <stdint.h>

#include "ledcube/Frame.h"
#include "test/support/board.h"

namespace ledcube {

// docs/effects.md's animation: the whole cube on and off, a step each 500 ms,
// dark before the first.
class Blink {
 public:
  void Step() { lit_ = !lit_; }
  void Draw(Frame& frame) const {
    if (lit_) {
      frame.SetVoxels();
    } else {
      frame.ClearVoxels();
    }
  }
  [[nodiscard]] static bool IsDone() { return false; }
  [[nodiscard]] static uint16_t GetMillisecondsPerStep() { return 500u; }

 private:
  bool lit_{false};
};

class AnimationTest : public CleanBoard {};

}  // namespace ledcube

#endif  // LEDCUBE_TEST_SUPPORT_FIXTURES_COMPONENT_ANIMATIONFIXTURE_H_
