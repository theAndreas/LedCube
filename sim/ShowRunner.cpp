// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "sim/ShowRunner.h"

#include <Utl.h>
#include <stdint.h>
#include <utl/attributes.h>

namespace ledcube::sim {

void ShowRunner::Begin() {
  simulation_.cube().Begin();
  // Cannot fail: the cube is ready after Begin().
  utl::Discard(simulation_.cube().Start());
}

void ShowRunner::Advance(uint32_t milliseconds) {
  simulation_.Advance(milliseconds, [this](uint32_t now) {
    show_.Update(simulation_.cube(), now);
  });
}

}  // namespace ledcube::sim
