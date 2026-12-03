// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later
//
// A cube as a Player or a Playlist drives it, for the tests on the host.

#ifndef LEDCUBE_TEST_LEDCUBE_FAKECUBE_H_
#define LEDCUBE_TEST_LEDCUBE_FAKECUBE_H_

#include <stdint.h>

#include "ledcube/Error.h"
#include "ledcube/Frame.h"

namespace ledcube {

// Draw() lends its frame unless one waits to be shown, as LedCube's does, and
// SetNextFrameReady() marks it waiting, unless the cube does not run.
struct FakeCube {
  template <typename Drawing>
  Error Draw(Drawing const& drawing) {
    if (waiting) {
      return Error::kWrongState;
    }
    drawing(frame);
    return Error::kNone;
  }

  Error SetNextFrameReady() {
    if (!running) {
      return Error::kWrongState;
    }
    waiting = true;
    ++frames_marked;
    return Error::kNone;
  }

  Frame frame{};
  bool waiting{false};
  bool running{true};
  uint8_t frames_marked{0u};
};

}  // namespace ledcube

#endif  // LEDCUBE_TEST_LEDCUBE_FAKECUBE_H_
