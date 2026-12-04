// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "sim/ShowRunner.h"

#include <stdint.h>

#include <algorithm>

#include "ledcube/attributes.h"

namespace ledcube::sim {

void ShowRunner::Begin() {
  simulation_.cube().Begin();
  // Cannot fail: the cube is ready after Begin().
  Discard(simulation_.cube().Start());
}

void ShowRunner::Advance(uint32_t milliseconds) {
  constexpr uint32_t kRefresh{CubeSimulation::kMillisecondsPerRefresh};
  uint32_t const capped{std::min(milliseconds, kMaxMillisecondsPerAdvance)};
  uint32_t const passed{pending_ + capped};
  uint32_t const run{(passed / kRefresh) * kRefresh};
  pending_ = passed - run;
  simulation_.Run(
      run, [this](uint32_t now) { show_.Update(simulation_.cube(), now); });
}

}  // namespace ledcube::sim
