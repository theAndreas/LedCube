// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later
//
// What the tests of test/unit/ledcube/platform/avr/bam_test.cpp share.

#ifndef LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_PLATFORM_AVR_BAM_FIXTURE_H_
#define LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_PLATFORM_AVR_BAM_FIXTURE_H_

#include <gtest/gtest.h>
#include <stdint.h>

#include <string>
#include <vector>

#include "ledcube/Frame.h"

namespace ledcube::internal {

// What the chain below was asked, in order.
inline std::vector<std::string>& ChainSteps() {
  static std::vector<std::string> steps{};
  return steps;
}

// The frame and the layer the chain below shifted in last.
struct Shifted {
  Frame const* frame;
  uint8_t layer;
};

inline Shifted& LastShifted() {
  static Shifted shifted{nullptr, 0u};
  return shifted;
}

// A chain that records what a slice asks of it.
struct SliceRecordingChain {
  static void Latch() { ChainSteps().emplace_back("latch"); }
  static void ShiftLayer(Frame const& frame, uint8_t layer) {
    ChainSteps().emplace_back("shift");
    LastShifted() = Shifted{&frame, layer};
  }
};

// A clock of the layers that keeps the count it is to light at.
struct RecordingClock {
  static uint16_t& Point() {
    static uint16_t point{0u};
    return point;
  }
  static void LightLate(uint16_t point) { Point() = point; }
  static uint16_t LastLightPoint() { return Point(); }
};

class BamTest : public ::testing::Test {
 protected:
  void TearDown() override {
    ChainSteps().clear();
    LastShifted() = Shifted{nullptr, 0u};
    RecordingClock::Point() = 0u;
  }
};

}  // namespace ledcube::internal

#endif  // LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_PLATFORM_AVR_BAM_FIXTURE_H_
