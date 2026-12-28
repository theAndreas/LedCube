// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later
//
// Steps an effect for the tests that look at it later on.

#ifndef LEDCUBE_TEST_SUPPORT_STEPPING_H_
#define LEDCUBE_TEST_SUPPORT_STEPPING_H_

#include <stdint.h>

#include "ledcube/Frame.h"

namespace ledcube {

template <typename Effect>
void StepBy(Effect& effect, uint16_t steps) {
  for (uint16_t i{0u}; i < steps; i++) {
    effect.Step();
  }
}

// What `Effect` shows `steps` after its start.
template <typename Effect>
Frame SeenAfter(uint16_t steps) {
  Effect effect;
  StepBy(effect, steps);
  Frame frame;
  effect.Draw(frame);
  return frame;
}

}  // namespace ledcube

#endif  // LEDCUBE_TEST_SUPPORT_STEPPING_H_
