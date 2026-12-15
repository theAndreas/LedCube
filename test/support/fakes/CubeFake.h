// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later
//
// A cube as a Player or a Playlist drives it, for the tests on the host.

#ifndef LEDCUBE_TEST_SUPPORT_FAKES_CUBEFAKE_H_
#define LEDCUBE_TEST_SUPPORT_FAKES_CUBEFAKE_H_

#include <Utl.h>
#include <stdint.h>
#include <utl/status.h>

#include "ledcube/Error.h"
#include "ledcube/Frame.h"

namespace ledcube {

// Draw() lends its frame unless one waits to be shown, as LedCube's does, and
// SetNextFrameReady() marks it waiting, unless the cube does not run.
struct CubeFake {
  template <typename Drawing>
  utl::Status Draw(Drawing const& drawing) {
    if (waiting) {
      return Error::kWrongState;
    }
    drawing(frame);
    return utl::Status::Ok();
  }

  utl::Status SetNextFrameReady() {
    if (!running) {
      return Error::kWrongState;
    }
    waiting = true;
    ++frames_marked;
    return utl::Status::Ok();
  }

  Frame frame{};
  bool waiting{false};
  bool running{true};
  uint8_t frames_marked{0u};
};

}  // namespace ledcube

#endif  // LEDCUBE_TEST_SUPPORT_FAKES_CUBEFAKE_H_
