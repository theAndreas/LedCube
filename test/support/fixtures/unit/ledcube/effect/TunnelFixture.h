// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later
//
// What the tests of test/unit/ledcube/effect/TunnelTest.cpp share.

#ifndef LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_EFFECT_TUNNELFIXTURE_H_
#define LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_EFFECT_TUNNELFIXTURE_H_

#include <stdint.h>

#include "ledcube/Frame.h"
#include "ledcube/effect/Tunnel.h"
#include "test/support/frames.h"

namespace ledcube {

// All that `tunnel` shows over `steps` steps.
inline Frame SeenOver(Tunnel& tunnel, uint16_t steps) {
  Frame seen;
  for (uint16_t i{0u}; i < steps; i++) {
    Frame frame;
    tunnel.Draw(frame);
    AddLit(seen, frame);
    tunnel.Step();
  }
  return seen;
}

}  // namespace ledcube

#endif  // LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_EFFECT_TUNNELFIXTURE_H_
