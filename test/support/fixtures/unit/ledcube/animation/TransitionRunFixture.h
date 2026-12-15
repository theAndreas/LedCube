// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later
//
// What the tests of test/unit/ledcube/animation/TransitionRunTest.cpp share.

#ifndef LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_ANIMATION_TRANSITIONRUNFIXTURE_H_
#define LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_ANIMATION_TRANSITIONRUNFIXTURE_H_

#include <stdint.h>

#include "ledcube/Frame.h"

namespace ledcube::internal {

constexpr uint32_t kStart{1000u};
// 1 s, in tenths.
constexpr uint8_t kOneSecond{10u};

inline Frame AllLit() {
  Frame frame;
  frame.SetVoxels();
  return frame;
}

}  // namespace ledcube::internal

#endif  // LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_ANIMATION_TRANSITIONRUNFIXTURE_H_
