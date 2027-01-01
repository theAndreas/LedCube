// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later
//
// A cube as the firmware drives it, for the tests of its show on the host.

#ifndef LEDCUBE_TEST_SUPPORT_FAKES_DIMMINGCUBEFAKE_H_
#define LEDCUBE_TEST_SUPPORT_FAKES_DIMMINGCUBEFAKE_H_

#include <stdint.h>
#include <utl/status.h>

#include "ledcube/Error.h"
#include "test/support/fakes/CubeFake.h"

namespace firmware {

// A cube as the firmware drives it: started, stopped and dimmed as well.
struct DimmingCubeFake : ledcube::CubeFake {
  utl::Status Start() {
    if (running) {
      return ledcube::Error::kWrongState;
    }
    running = true;
    return utl::Status::Ok();
  }
  utl::Status Stop() {
    if (!running) {
      return ledcube::Error::kWrongState;
    }
    running = false;
    return utl::Status::Ok();
  }
  utl::Status SetBrightness(uint8_t level) {
    brightness = level;
    return utl::Status::Ok();
  }

  uint8_t brightness{255u};
};

}  // namespace firmware

#endif  // LEDCUBE_TEST_SUPPORT_FAKES_DIMMINGCUBEFAKE_H_
