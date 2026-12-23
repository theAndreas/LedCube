// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later
//
// What the tests of test/unit/firmware/ share: a cube that dims, and the
// messages of the firmware on its show, answered into a string.

#ifndef LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_FIRMWARE_FIRMWAREFIXTURE_H_
#define LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_FIRMWARE_FIRMWAREFIXTURE_H_

#include <Arduino.h>
#include <gtest/gtest.h>
#include <stddef.h>
#include <stdint.h>
#include <utl/command/command_answer.h>
#include <utl/status.h>
#include <utl/string_view.h>

#include <string>
#include <tuple>
#include <utility>

#include "extras/firmware/src/Animations.h"
#include "extras/firmware/src/Messages.h"
#include "extras/firmware/src/Settings.h"
#include "extras/firmware/src/Show.h"
#include "ledcube/Error.h"
#include "ledcube/Frame.h"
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
  void SetUp() override { TheSettings() = kDefaultSettings; }

  // The answer to `line`, read at `now` with 345 bytes free.
  std::string Send(char const* line, uint32_t now = 0u) {
    return SendLine(line, false, now);
  }

  // The answer to a line cut as too long.
  std::string SendTooLong(char const* line) { return SendLine(line, true, 0u); }

  DimmingCubeFake& cube() { return cube_; }
  TestShow& show() { return show_; }

 private:
  std::string SendLine(char const* line, bool too_long, uint32_t now) {
    MockSerial out;
    utl::CommandAnswer answer{out};
    messages_.Handle(utl::string_view{line}, too_long, Readings{now, 345u},
                     answer);
    return out.output;
  }

  DimmingCubeFake cube_;
  TestShow show_{cube_};
  Messages<TestShow> messages_{show_};
};

// The time of a step of an effect, as the firmware starts, as answered.
inline std::string OwnSpeed(uint8_t effect) {
  return std::to_string(kDefaultSettings.effect_speeds[effect]);
}

// The animations of the firmware, as a tuple, to make each by its number.
using AnimationTuple = WithAnimations<std::tuple>;

// Whether the effect of each number in `Numbers` starts at the time the
// settings as the firmware starts give it, its own.
template <size_t... Numbers>
bool StartAtTheirOwnTimes(std::index_sequence<Numbers...> /*numbers*/) {
  return (... && (typename std::tuple_element_t<Numbers, AnimationTuple>::Base{}
                      .GetMillisecondsPerStep() ==
                  kDefaultSettings.effect_speeds[Numbers]));
}

// Whether any voxel of `frame` is lit.
inline bool IsLit(ledcube::Frame const& frame) {
  bool lit{false};
  for (uint8_t z{0u}; z < 8u; z++) {
    for (uint8_t y{0u}; y < 8u; y++) {
      lit = lit || (frame.GetVoxelsX(y, z) != 0u);
    }
  }
  return lit;
}

}  // namespace firmware

#endif  // LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_FIRMWARE_FIRMWAREFIXTURE_H_
