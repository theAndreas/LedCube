// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later
//
// What the tests of test/unit/ledcube/hardware/bam_test.cpp share.

#ifndef LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_HARDWARE_BAM_FIXTURE_H_
#define LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_HARDWARE_BAM_FIXTURE_H_

#include <avr/io.h>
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

class BamTest : public ::testing::Test {
 protected:
  void TearDown() override {
    ChainSteps().clear();
    LastShifted() = Shifted{nullptr, 0u};
    OCR1B = 0u;
  }
};

}  // namespace ledcube::internal

#endif  // LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_HARDWARE_BAM_FIXTURE_H_
