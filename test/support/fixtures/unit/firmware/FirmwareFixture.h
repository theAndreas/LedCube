// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later
//
// What the tests of test/unit/firmware/ share: a cube that dims, and the
// messages of the firmware on its show, answered into a string.

#ifndef LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_FIRMWARE_FIRMWAREFIXTURE_H_
#define LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_FIRMWARE_FIRMWAREFIXTURE_H_

#include <Arduino.h>
#include <gtest/gtest.h>
#include <stdint.h>
#include <utl/command/command_answer.h>
#include <utl/status.h>
#include <utl/string_view.h>

#include <string>

#include "extras/firmware/src/Messages.h"
#include "extras/firmware/src/Settings.h"
#include "extras/firmware/src/Show.h"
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

using TestShow = Show<DimmingCubeFake>;

// The settings as the firmware starts, the show on a cube, and its messages.
class FirmwareTest : public ::testing::Test {
 protected:
  void SetUp() override { settings = DefaultSettings(); }

  // The answer to `line`, read at `now` with 345 bytes free.
  std::string Send(char const* line, uint32_t now = 0u) {
    return SendLine(line, false, now);
  }

  // The answer to a line cut as too long.
  std::string SendTooLong(char const* line) { return SendLine(line, true, 0u); }

  DimmingCubeFake cube;
  TestShow show{cube};
  Messages<TestShow> messages{show};

 private:
  std::string SendLine(char const* line, bool too_long, uint32_t now) {
    MockSerial out;
    utl::CommandAnswer answer{out};
    messages.Handle(utl::string_view{line}, too_long, Readings{now, 345u},
                    answer);
    return out.output;
  }
};

}  // namespace firmware

#endif  // LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_FIRMWARE_FIRMWAREFIXTURE_H_
