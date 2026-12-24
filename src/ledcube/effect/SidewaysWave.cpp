// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/effect/SidewaysWave.h"

#include <stdint.h>

#include "ledcube/Frame.h"
#include "ledcube/math/sine.h"

namespace ledcube {
namespace {

using Settings = internal::SidewaysWaveSettings;

}  // namespace

SidewaysWave::SidewaysWave(uint16_t milliseconds_per_step)
    : milliseconds_per_step_{milliseconds_per_step} {}

void SidewaysWave::Step() {
  phase_ = static_cast<uint8_t>(phase_ + Settings::kPhasePerStep);
}

void SidewaysWave::Draw(Frame& frame) const {
  frame.ClearVoxels();
  for (uint_fast8_t x{0u}; x < kLedsPerSide; x++) {
    auto const phase{
        static_cast<uint8_t>(phase_ + (x * Settings::kPhasePerVoxel))};
    frame.SetVoxelsZ(static_cast<uint8_t>(x), ToCoordinate(Sine(phase)),
                     internal::kRowLit);
  }
}

}  // namespace ledcube
